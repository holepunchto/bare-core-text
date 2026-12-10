#import "bridging.h"

static js_value_t *
bare_core_text_frame_get_lines(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  CFTypeRef frame;
  if (!bare_core_text__read_cf_type(env, registry, argv[0], "frame", CTFrameGetTypeID(), "CTFrame", &frame)) return NULL;

  CFArrayRef lines = CTFrameGetLines((CTFrameRef) frame);

  CFIndex count = CFArrayGetCount(lines);

  js_value_t *result;
  err = js_create_array_with_length(env, (size_t) count, &result);
  assert(err == 0);

  for (CFIndex i = 0; i < count; i++) {
    js_value_t *tag = bare_foundation_bridge(env, registry, (__bridge id) CFArrayGetValueAtIndex(lines, i));

    err = js_set_element(env, result, (uint32_t) i, tag);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_core_text_frame_get_visible_string_range(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  CFTypeRef frame;
  if (!bare_core_text__read_cf_type(env, registry, argv[0], "frame", CTFrameGetTypeID(), "CTFrame", &frame)) return NULL;

  return bare_core_text__from_range(env, CTFrameGetVisibleStringRange((CTFrameRef) frame));
}
