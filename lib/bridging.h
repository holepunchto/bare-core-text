#pragma once

#import <assert.h>
#import <js.h>
#import <math.h>
#import <stdlib.h>

#import <CoreText/CoreText.h>
#import <Foundation/Foundation.h>

#import "registry.h"
#import "values.h"

static bool
bare_core_text__read_number(js_env_t *env, js_value_t *value, const char *name) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_number) return true;

  err = js_throw_type_errorf(env, NULL, "Expected a number for '%s'", name);
  assert(err == 0);

  return false;
}

static bool
bare_core_text__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  if (!bare_core_text__read_number(env, value, name)) return false;

  int err = js_get_value_double(env, value, result);
  assert(err == 0);

  return true;
}

// Core Text reads `CGFLOAT_MAX` as no limit.
static bool
bare_core_text__read_constraint(js_env_t *env, js_value_t *value, const char *name, CGFloat *result) {
  double number;
  if (!bare_core_text__read_double(env, value, name, &number)) return false;

  *result = number == INFINITY ? CGFLOAT_MAX : (CGFloat) number;

  return true;
}

static bool
bare_core_text__read_int64(js_env_t *env, js_value_t *value, const char *name, int64_t *result) {
  double number;
  if (!bare_core_text__read_double(env, value, name, &number)) return false;

  if (!isfinite(number) || number != trunc(number) || fabs(number) > 9007199254740991.0) {
    int err = js_throw_type_errorf(env, NULL, "Expected an integer for '%s'", name);
    assert(err == 0);

    return false;
  }

  *result = (int64_t) number;

  return true;
}

static bool
bare_core_text__read_range(js_env_t *env, js_value_t *location, js_value_t *length, CFRange *result) {
  int64_t start, count;
  if (!bare_core_text__read_int64(env, location, "location", &start)) return false;
  if (!bare_core_text__read_int64(env, length, "length", &count)) return false;

  *result = CFRangeMake((CFIndex) start, (CFIndex) count);

  return true;
}

// Read an object of a Core Foundation type, such as a `CTFramesetterRef`.
// `label` names the type in errors.
static bool
bare_core_text__read_cf_type(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, const char *name, CFTypeID type, const char *label, CFTypeRef *result) {
  int err;

  void *object;
  if (bare_foundation_read_tag(env, registry, value, name, &object) < 0) return false;

  if (CFGetTypeID((CFTypeRef) object) != type) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a %s", name, label);
    assert(err == 0);

    return false;
  }

  *result = (CFTypeRef) object;

  return true;
}

// Frame attributes are an `NSDictionary`, which is toll-free bridged with
// `CFDictionaryRef`.
static bool
bare_core_text__read_frame_attributes(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, CFDictionaryRef *result) {
  NSDictionary<NSString *, id> *attributes;
  if (bare_foundation_read_nullable_dictionary(env, registry, value, &attributes) < 0) return false;

  *result = (__bridge CFDictionaryRef) attributes;

  return true;
}

static void
bare_core_text__set_double(js_env_t *env, js_value_t *object, const char *name, double value) {
  int err;

  js_value_t *val;
  err = js_create_double(env, value, &val);
  assert(err == 0);

  err = js_set_named_property(env, object, name, val);
  assert(err == 0);
}

static double
bare_core_text__from_constraint(CGFloat value) {
  return value == CGFLOAT_MAX ? INFINITY : (double) value;
}

static js_value_t *
bare_core_text__from_size(js_env_t *env, CGSize size) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  bare_core_text__set_double(env, result, "width", bare_core_text__from_constraint(size.width));
  bare_core_text__set_double(env, result, "height", bare_core_text__from_constraint(size.height));

  return result;
}

static js_value_t *
bare_core_text__from_range(js_env_t *env, CFRange range) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  bare_core_text__set_double(env, result, "location", (double) range.location);
  bare_core_text__set_double(env, result, "length", (double) range.length);

  return result;
}

static js_value_t *
bare_core_text__from_string(js_env_t *env, CFStringRef string) {
  int err;

  CFIndex length = CFStringGetLength(string);

  UniChar *characters = malloc(sizeof(UniChar) * (length > 0 ? length : 1));
  assert(characters != NULL);

  CFStringGetCharacters(string, CFRangeMake(0, length), characters);

  js_value_t *result;
  err = js_create_string_utf16le(env, (const utf16_t *) characters, (size_t) length, &result);
  assert(err == 0);

  free(characters);

  return result;
}
