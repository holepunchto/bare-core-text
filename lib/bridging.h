#pragma once

#import <assert.h>
#import <js.h>

#import <CoreText/CoreText.h>
#import <Foundation/Foundation.h>

#import "registry.h"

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

static bool
bare_core_text__read_int64(js_env_t *env, js_value_t *value, const char *name, int64_t *result) {
  if (!bare_core_text__read_number(env, value, name)) return false;

  int err = js_get_value_int64(env, value, result);
  assert(err == 0);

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
static bool
bare_core_text__read_cf_type(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, const char *name, CFTypeID type, CFTypeRef *result) {
  int err;

  void *object;
  if (bare_foundation_read_tag(env, registry, value, name, &object) < 0) return false;

  if (CFGetTypeID((CFTypeRef) object) != type) {
    err = js_throw_type_errorf(env, NULL, "Expected '%s' to be a %s", name, name);
    assert(err == 0);

    return false;
  }

  *result = (CFTypeRef) object;

  return true;
}

@protocol BareCoreTextPath
@property (readonly) CGPathRef CGPath;
@end

// A path comes from another addon, such as a bezier path of AppKit or UIKit,
// and is asked for its `CGPath` by selector. That keeps AppKit and UIKit out
// of here.
static bool
bare_core_text__read_path(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, CGPathRef *result) {
  int err;

  void *object;
  if (bare_foundation_read_tag(env, registry, value, "path", &object) < 0) return false;

  if (![(__bridge id) object respondsToSelector:@selector(CGPath)]) {
    err = js_throw_type_error(env, NULL, "Expected 'path' to be a path");
    assert(err == 0);

    return false;
  }

  *result = ((__bridge id<BareCoreTextPath>) object).CGPath;

  return true;
}

// Frame attributes are not bound, so the argument is always `null`.
static bool
bare_core_text__read_frame_attributes(js_env_t *env, js_value_t *value) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) return true;

  err = js_throw_type_error(env, NULL, "Expected null for 'frameAttributes'");
  assert(err == 0);

  return false;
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

static js_value_t *
bare_core_text__from_size(js_env_t *env, CGSize size) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  bare_core_text__set_double(env, result, "width", size.width);
  bare_core_text__set_double(env, result, "height", size.height);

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
