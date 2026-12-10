#import "bridging.h"

static js_value_t *
bare_core_text_line_get_string_range(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  CFTypeRef line;
  if (!bare_core_text__read_cf_type(env, registry, argv[0], "line", CTLineGetTypeID(), "CTLine", &line)) return NULL;

  return bare_core_text__from_range(env, CTLineGetStringRange((CTLineRef) line));
}
