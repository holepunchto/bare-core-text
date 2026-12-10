#import "bridging.h"

static js_value_t *
bare_core_text_framesetter_create_with_attributed_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *string;
  if (bare_foundation_read_type(env, registry, argv[0], "attrString", [NSAttributedString class], &string) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    CTFramesetterRef framesetter = CTFramesetterCreateWithAttributedString((CFAttributedStringRef) string);

    result = bare_foundation_bridge(env, registry, [(__bridge id) framesetter autorelease]);
  }

  return result;
}

static js_value_t *
bare_core_text_framesetter_suggest_frame_size_with_constraints(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 6;
  js_value_t *argv[6];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 6);

  CFTypeRef framesetter;
  if (!bare_core_text__read_cf_type(env, registry, argv[0], "framesetter", CTFramesetterGetTypeID(), "CTFramesetter", &framesetter)) return NULL;

  CFRange range;
  if (!bare_core_text__read_range(env, argv[1], argv[2], &range)) return NULL;

  CGFloat width;
  if (!bare_core_text__read_constraint(env, argv[4], "width", &width)) return NULL;

  CGFloat height;
  if (!bare_core_text__read_constraint(env, argv[5], "height", &height)) return NULL;

  // Core Text leaves the fit range alone for a range outside the string.
  CFRange fit_range = CFRangeMake(0, 0);
  CGSize size;

  @autoreleasepool {
    CFDictionaryRef attributes;
    if (!bare_core_text__read_frame_attributes(env, registry, argv[3], &attributes)) return NULL;

    size = CTFramesetterSuggestFrameSizeWithConstraints(
      (CTFramesetterRef) framesetter, range, attributes, CGSizeMake(width, height), &fit_range);
  }

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  err = js_set_named_property(env, result, "result", bare_core_text__from_size(env, size));
  assert(err == 0);

  err = js_set_named_property(env, result, "fitRange", bare_core_text__from_range(env, fit_range));
  assert(err == 0);

  return result;
}

static js_value_t *
bare_core_text_framesetter_create_frame(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 5);

  CFTypeRef framesetter;
  if (!bare_core_text__read_cf_type(env, registry, argv[0], "framesetter", CTFramesetterGetTypeID(), "CTFramesetter", &framesetter)) return NULL;

  CFRange range;
  if (!bare_core_text__read_range(env, argv[1], argv[2], &range)) return NULL;

  js_value_t *result;

  @autoreleasepool {
    CFTypeRef path;
    if (!bare_core_text__read_cf_type(env, registry, argv[3], "path", CGPathGetTypeID(), "CGPath", &path)) return NULL;

    CFDictionaryRef attributes;
    if (!bare_core_text__read_frame_attributes(env, registry, argv[4], &attributes)) return NULL;

    CTFrameRef frame = CTFramesetterCreateFrame((CTFramesetterRef) framesetter, range, (CGPathRef) path, attributes);

    result = bare_foundation_bridge(env, registry, [(__bridge id) frame autorelease]);
  }

  return result;
}
