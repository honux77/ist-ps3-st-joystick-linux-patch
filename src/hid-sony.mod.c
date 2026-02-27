#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x7210a8be, "power_supply_get_drvdata" },
	{ 0xe1e1f979, "_raw_spin_lock_irqsave" },
	{ 0x81a1a811, "_raw_spin_unlock_irqrestore" },
	{ 0x058c185a, "jiffies" },
	{ 0x32feeafc, "mod_timer" },
	{ 0x8c18c8e2, "usb_submit_urb" },
	{ 0x8fa9ec22, "hid_unregister_driver" },
	{ 0x740648c4, "ida_destroy" },
	{ 0xa53f4e29, "memcpy" },
	{ 0x888b8f57, "strcmp" },
	{ 0xc3903505, "hid_open_report" },
	{ 0x3cfc5883, "hid_hw_start" },
	{ 0x82a463a6, "hid_is_usb" },
	{ 0x3fdc3369, "usb_alloc_urb" },
	{ 0x02f9bbf0, "timer_init_key" },
	{ 0x0c8e9a2d, "usb_free_urb" },
	{ 0x23f541ee, "hid_hw_stop" },
	{ 0x1791f904, "input_event" },
	{ 0xaef1f20d, "system_wq" },
	{ 0x49733ad6, "queue_work_on" },
	{ 0x869ea4b2, "input_mt_report_slot_state" },
	{ 0x2aca4635, "input_mt_sync_frame" },
	{ 0x23f541ee, "hid_hw_close" },
	{ 0x4c3d335e, "ida_free" },
	{ 0x2d88a3ab, "cancel_work_sync" },
	{ 0x2352b148, "timer_delete_sync" },
	{ 0x30496fd8, "hid_hw_request" },
	{ 0xbd03ed67, "__ref_stack_chk_guard" },
	{ 0x173ec8da, "sscanf" },
	{ 0xd98156e2, "ida_alloc_range" },
	{ 0x43a349ca, "strlen" },
	{ 0x88fac715, "devm_led_classdev_register_ext" },
	{ 0xe9a596fa, "input_mt_init_slots" },
	{ 0xe84e4ca2, "input_set_capability" },
	{ 0x744c1eb8, "input_ff_create_memless" },
	{ 0x03b2cc6f, "devm_kasprintf" },
	{ 0x5cedb805, "devm_power_supply_register" },
	{ 0x53c812f3, "power_supply_powers" },
	{ 0x276a6da3, "hid_hw_open" },
	{ 0xfbacea03, "hid_validate_values" },
	{ 0xd272d446, "__stack_chk_fail" },
	{ 0xff7fbdd1, "___ratelimit" },
	{ 0xe8213e80, "_printk" },
	{ 0xd272d446, "__fentry__" },
	{ 0x5a844b26, "__x86_indirect_thunk_rax" },
	{ 0xd272d446, "__x86_return_thunk" },
	{ 0x66eefa12, "__hid_register_driver" },
	{ 0x23f25c0a, "__dynamic_pr_debug" },
	{ 0x9b1de7cb, "_dev_err" },
	{ 0x90a48d82, "__ubsan_handle_out_of_bounds" },
	{ 0x9b1de7cb, "_dev_info" },
	{ 0xbd03ed67, "random_kmalloc_seed" },
	{ 0xfaabfe5e, "kmalloc_caches" },
	{ 0xc064623f, "__kmalloc_cache_noprof" },
	{ 0xc794e83a, "hid_hw_raw_request" },
	{ 0xcb8b6ec6, "kfree" },
	{ 0xdc5610bd, "hid_hw_output_report" },
	{ 0x9b1de7cb, "_dev_warn" },
	{ 0x386e4ba3, "kmemdup_noprof" },
	{ 0xc3070fdd, "devm_input_allocate_device" },
	{ 0x9479a1e8, "strnlen" },
	{ 0x79fd4f39, "devm_kmalloc" },
	{ 0x40a621c5, "snprintf" },
	{ 0x26f01efb, "input_register_device" },
	{ 0x06abbccc, "input_set_abs_params" },
	{ 0xb247f503, "input_alloc_absinfo" },
	{ 0xe54e0a6b, "__fortify_panic" },
	{ 0xbebe66ff, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0x7210a8be,
	0xe1e1f979,
	0x81a1a811,
	0x058c185a,
	0x32feeafc,
	0x8c18c8e2,
	0x8fa9ec22,
	0x740648c4,
	0xa53f4e29,
	0x888b8f57,
	0xc3903505,
	0x3cfc5883,
	0x82a463a6,
	0x3fdc3369,
	0x02f9bbf0,
	0x0c8e9a2d,
	0x23f541ee,
	0x1791f904,
	0xaef1f20d,
	0x49733ad6,
	0x869ea4b2,
	0x2aca4635,
	0x23f541ee,
	0x4c3d335e,
	0x2d88a3ab,
	0x2352b148,
	0x30496fd8,
	0xbd03ed67,
	0x173ec8da,
	0xd98156e2,
	0x43a349ca,
	0x88fac715,
	0xe9a596fa,
	0xe84e4ca2,
	0x744c1eb8,
	0x03b2cc6f,
	0x5cedb805,
	0x53c812f3,
	0x276a6da3,
	0xfbacea03,
	0xd272d446,
	0xff7fbdd1,
	0xe8213e80,
	0xd272d446,
	0x5a844b26,
	0xd272d446,
	0x66eefa12,
	0x23f25c0a,
	0x9b1de7cb,
	0x90a48d82,
	0x9b1de7cb,
	0xbd03ed67,
	0xfaabfe5e,
	0xc064623f,
	0xc794e83a,
	0xcb8b6ec6,
	0xdc5610bd,
	0x9b1de7cb,
	0x386e4ba3,
	0xc3070fdd,
	0x9479a1e8,
	0x79fd4f39,
	0x40a621c5,
	0x26f01efb,
	0x06abbccc,
	0xb247f503,
	0xe54e0a6b,
	0xbebe66ff,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"power_supply_get_drvdata\0"
	"_raw_spin_lock_irqsave\0"
	"_raw_spin_unlock_irqrestore\0"
	"jiffies\0"
	"mod_timer\0"
	"usb_submit_urb\0"
	"hid_unregister_driver\0"
	"ida_destroy\0"
	"memcpy\0"
	"strcmp\0"
	"hid_open_report\0"
	"hid_hw_start\0"
	"hid_is_usb\0"
	"usb_alloc_urb\0"
	"timer_init_key\0"
	"usb_free_urb\0"
	"hid_hw_stop\0"
	"input_event\0"
	"system_wq\0"
	"queue_work_on\0"
	"input_mt_report_slot_state\0"
	"input_mt_sync_frame\0"
	"hid_hw_close\0"
	"ida_free\0"
	"cancel_work_sync\0"
	"timer_delete_sync\0"
	"hid_hw_request\0"
	"__ref_stack_chk_guard\0"
	"sscanf\0"
	"ida_alloc_range\0"
	"strlen\0"
	"devm_led_classdev_register_ext\0"
	"input_mt_init_slots\0"
	"input_set_capability\0"
	"input_ff_create_memless\0"
	"devm_kasprintf\0"
	"devm_power_supply_register\0"
	"power_supply_powers\0"
	"hid_hw_open\0"
	"hid_validate_values\0"
	"__stack_chk_fail\0"
	"___ratelimit\0"
	"_printk\0"
	"__fentry__\0"
	"__x86_indirect_thunk_rax\0"
	"__x86_return_thunk\0"
	"__hid_register_driver\0"
	"__dynamic_pr_debug\0"
	"_dev_err\0"
	"__ubsan_handle_out_of_bounds\0"
	"_dev_info\0"
	"random_kmalloc_seed\0"
	"kmalloc_caches\0"
	"__kmalloc_cache_noprof\0"
	"hid_hw_raw_request\0"
	"kfree\0"
	"hid_hw_output_report\0"
	"_dev_warn\0"
	"kmemdup_noprof\0"
	"devm_input_allocate_device\0"
	"strnlen\0"
	"devm_kmalloc\0"
	"snprintf\0"
	"input_register_device\0"
	"input_set_abs_params\0"
	"input_alloc_absinfo\0"
	"__fortify_panic\0"
	"module_layout\0"
;

MODULE_INFO(depends, "hid,usbhid,ff-memless");

MODULE_ALIAS("hid:b0003g*v0000054Cp00000268");
MODULE_ALIAS("hid:b0003g*v0000054Cp0000042F");
MODULE_ALIAS("hid:b0005g*v0000054Cp0000042F");
MODULE_ALIAS("hid:b0003g*v0000054Cp000003D5");
MODULE_ALIAS("hid:b0005g*v0000054Cp000003D5");
MODULE_ALIAS("hid:b0005g*v0000054Cp00000268");
MODULE_ALIAS("hid:b0003g*v0000054Cp0000024B");
MODULE_ALIAS("hid:b0003g*v0000054Cp00000374");
MODULE_ALIAS("hid:b0003g*v0000054Cp00000002");
MODULE_ALIAS("hid:b0003g*v0000054Cp00001000");
MODULE_ALIAS("hid:b0005g*v0000054Cp00000306");
MODULE_ALIAS("hid:b0005g*v0000046Dp00000306");
MODULE_ALIAS("hid:b0005g*v00000609p00000306");
MODULE_ALIAS("hid:b0003g*v00001345p00003008");
MODULE_ALIAS("hid:b0005g*v00000609p00000368");
MODULE_ALIAS("hid:b0005g*v00000609p00000369");
MODULE_ALIAS("hid:b0003g*v000012BAp0000074B");
MODULE_ALIAS("hid:b0003g*v00001430p0000474C");
MODULE_ALIAS("hid:b0003g*v000012BAp00000100");
MODULE_ALIAS("hid:b0003g*v00001430p000007BB");

MODULE_INFO(srcversion, "9096D9EB40C0D70DBB5E24E");
