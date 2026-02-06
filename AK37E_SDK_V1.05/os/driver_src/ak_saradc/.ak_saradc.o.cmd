cmd_/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o := arm-anykav500-linux-uclibcgnueabi-gcc -Wp,-MD,/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/.ak_saradc.o.d -nostdinc -isystem /opt/arm-anykav500-linux-uclibcgnueabi/bin/../lib/gcc/arm-anykav500-linux-uclibcgnueabi/4.9.4/include -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include -Iarch/arm/include/generated/uapi -Iarch/arm/include/generated  -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include -Iinclude -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi -Iarch/arm/include/generated/uapi -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi -Iinclude/generated/uapi -include /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kconfig.h   -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc -D__KERNEL__ -mlittle-endian   -I/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/mach-anycloud/include -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -std=gnu89 -fno-PIE -fno-dwarf2-cfi-asm -fno-omit-frame-pointer -mapcs -mno-sched-prolog -fno-ipa-sra -mabi=aapcs-linux -mno-thumb-interwork -mfpu=vfp -marm -D__LINUX_ARM_ARCH__=5 -march=armv5te -mtune=arm9tdmi -msoft-float -Uarm -fno-delete-null-pointer-checks -Wno-maybe-uninitialized -O2 --param=allow-store-data-races=0 -DCC_HAVE_ASM_GOTO -Wframe-larger-than=4096 -fno-stack-protector -Wno-unused-but-set-variable -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-var-tracking-assignments -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-merge-all-constants -fmerge-constants -fno-stack-check -fconserve-stack -Werror=implicit-int -Werror=strict-prototypes -Werror=date-time -O1 -Wno-unused-variable -Wno-unused-value -Wno-unused-label -Wno-unused-parameter -Wno-unused-function -Wno-unused -Wno-error=date-time -Wno-date-time -Wall -DCONFIG_LITTLE_ENDIAN  -DMODULE  -D"KBUILD_STR(s)=$(pound)s" -D"KBUILD_BASENAME=KBUILD_STR(ak_saradc)"  -D"KBUILD_MODNAME=KBUILD_STR(ak_saradc)" -c -o /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.c

source_/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o := /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.c

deps_/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o := \
    $(wildcard include/config/mach/ak37d.h) \
    $(wildcard include/config/mach/ak37e.h) \
    $(wildcard include/config/mach/ak39ev330.h) \
    $(wildcard include/config/pm.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/module.h \
    $(wildcard include/config/modules.h) \
    $(wildcard include/config/sysfs.h) \
    $(wildcard include/config/unused/symbols.h) \
    $(wildcard include/config/module/sig.h) \
    $(wildcard include/config/modules/tree/lookup.h) \
    $(wildcard include/config/generic/bug.h) \
    $(wildcard include/config/kallsyms.h) \
    $(wildcard include/config/smp.h) \
    $(wildcard include/config/tracepoints.h) \
    $(wildcard include/config/tracing.h) \
    $(wildcard include/config/event/tracing.h) \
    $(wildcard include/config/ftrace/mcount/record.h) \
    $(wildcard include/config/livepatch.h) \
    $(wildcard include/config/module/unload.h) \
    $(wildcard include/config/constructors.h) \
    $(wildcard include/config/debug/set/module/ronx.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/list.h \
    $(wildcard include/config/debug/list.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/types.h \
    $(wildcard include/config/have/uid16.h) \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbdaf.h) \
    $(wildcard include/config/arch/dma/addr/t/64bit.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
    $(wildcard include/config/64bit.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/int-ll64.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/int-ll64.h \
  arch/arm/include/generated/asm/bitsperlong.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitsperlong.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/bitsperlong.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/posix_types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/stddef.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/stddef.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/compiler.h \
    $(wildcard include/config/sparse/rcu/pointer.h) \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/kasan.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
    $(wildcard include/config/kprobes.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
    $(wildcard include/config/gcov/kernel.h) \
    $(wildcard include/config/arch/use/builtin/bswap.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/posix_types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/posix_types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/poison.h \
    $(wildcard include/config/illegal/pointer/value.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/const.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kernel.h \
    $(wildcard include/config/preempt/voluntary.h) \
    $(wildcard include/config/debug/atomic/sleep.h) \
    $(wildcard include/config/mmu.h) \
    $(wildcard include/config/prove/locking.h) \
    $(wildcard include/config/panic/timeout.h) \
  /opt/arm-anykav500-linux-uclibcgnueabi/lib/gcc/arm-anykav500-linux-uclibcgnueabi/4.9.4/include/stdarg.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/linkage.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/stringify.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/export.h \
    $(wildcard include/config/have/underscore/symbol/prefix.h) \
    $(wildcard include/config/modversions.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/linkage.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bitops.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bits.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/bitops.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/irqflags.h \
    $(wildcard include/config/trace/irqflags.h) \
    $(wildcard include/config/irqsoff/tracer.h) \
    $(wildcard include/config/preempt/tracer.h) \
    $(wildcard include/config/trace/irqflags/support.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/typecheck.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/irqflags.h \
    $(wildcard include/config/cpu/v7m.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/ptrace.h \
    $(wildcard include/config/arm/thumb.h) \
    $(wildcard include/config/thumb2/kernel.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/ptrace.h \
    $(wildcard include/config/cpu/endian/be8.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/hwcap.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/hwcap.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/irqflags.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/barrier.h \
    $(wildcard include/config/cpu/32v6k.h) \
    $(wildcard include/config/cpu/xsc3.h) \
    $(wildcard include/config/cpu/fa526.h) \
    $(wildcard include/config/arm/heavy/mb.h) \
    $(wildcard include/config/arch/has/barriers.h) \
    $(wildcard include/config/arm/dma/mem/bufferable.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/non-atomic.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/fls64.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/sched.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/hweight.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/arch_hweight.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/const_hweight.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/lock.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/le.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/byteorder.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/byteorder/little_endian.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/byteorder/little_endian.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/swab.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/swab.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/swab.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/swab.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/byteorder/generic.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bitops/ext2-atomic-setbit.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/log2.h \
    $(wildcard include/config/arch/has/ilog2/u32.h) \
    $(wildcard include/config/arch/has/ilog2/u64.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/printk.h \
    $(wildcard include/config/message/loglevel/default.h) \
    $(wildcard include/config/early/printk.h) \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/dynamic/debug.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/init.h \
    $(wildcard include/config/broken/rodata.h) \
    $(wildcard include/config/lto.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kern_levels.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/cache.h \
    $(wildcard include/config/arch/has/cache/line/size.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/kernel.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/sysinfo.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/cache.h \
    $(wildcard include/config/arm/l1/cache/shift.h) \
    $(wildcard include/config/aeabi.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/dynamic_debug.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/stat.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/stat.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/stat.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/time.h \
    $(wildcard include/config/arch/uses/gettimeoffset.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/seqlock.h \
    $(wildcard include/config/debug/lock/alloc.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/spinlock.h \
    $(wildcard include/config/debug/spinlock.h) \
    $(wildcard include/config/generic/lockbreak.h) \
    $(wildcard include/config/preempt.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/preempt.h \
    $(wildcard include/config/preempt/count.h) \
    $(wildcard include/config/debug/preempt.h) \
    $(wildcard include/config/preempt/notifiers.h) \
  arch/arm/include/generated/asm/preempt.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/preempt.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/thread_info.h \
    $(wildcard include/config/compat.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bug.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/bug.h \
    $(wildcard include/config/bug.h) \
    $(wildcard include/config/debug/bugverbose.h) \
    $(wildcard include/config/arm/lpae.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/opcodes.h \
    $(wildcard include/config/cpu/endian/be32.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/bug.h \
    $(wildcard include/config/generic/bug/relative/pointers.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/thread_info.h \
    $(wildcard include/config/crunch.h) \
    $(wildcard include/config/arm/thumbee.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/fpstate.h \
    $(wildcard include/config/vfpv3.h) \
    $(wildcard include/config/iwmmxt.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/page.h \
    $(wildcard include/config/cpu/copy/v4wt.h) \
    $(wildcard include/config/cpu/copy/v4wb.h) \
    $(wildcard include/config/cpu/copy/feroceon.h) \
    $(wildcard include/config/cpu/copy/fa.h) \
    $(wildcard include/config/cpu/sa1100.h) \
    $(wildcard include/config/cpu/xscale.h) \
    $(wildcard include/config/cpu/copy/v6.h) \
    $(wildcard include/config/kuser/helpers.h) \
    $(wildcard include/config/have/arch/pfn/valid.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/glue.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/pgtable-2level-types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/memory.h \
    $(wildcard include/config/need/mach/memory/h.h) \
    $(wildcard include/config/page/offset.h) \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/dram/base.h) \
    $(wildcard include/config/dram/size.h) \
    $(wildcard include/config/have/tcm.h) \
    $(wildcard include/config/arm/patch/phys/virt.h) \
    $(wildcard include/config/phys/offset.h) \
    $(wildcard include/config/virt/to/bus.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/sizes.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/memory_model.h \
    $(wildcard include/config/flatmem.h) \
    $(wildcard include/config/discontigmem.h) \
    $(wildcard include/config/sparsemem/vmemmap.h) \
    $(wildcard include/config/sparsemem.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pfn.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/getorder.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bottom_half.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/spinlock_types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/spinlock_types_up.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/lockdep.h \
    $(wildcard include/config/lockdep.h) \
    $(wildcard include/config/lock/stat.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rwlock_types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/spinlock_up.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/processor.h \
    $(wildcard include/config/have/hw/breakpoint.h) \
    $(wildcard include/config/arm/errata/754327.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/hw_breakpoint.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/unified.h \
    $(wildcard include/config/arm/asm/unified.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rwlock.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/spinlock_api_up.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/atomic.h \
    $(wildcard include/config/generic/atomic64.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/atomic.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/prefetch.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/cmpxchg.h \
    $(wildcard include/config/cpu/sa110.h) \
    $(wildcard include/config/cpu/v6.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/cmpxchg-local.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/cmpxchg.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/atomic64.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/atomic-long.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/math64.h \
    $(wildcard include/config/arch/supports/int128.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/div64.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/compiler.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/time64.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/time.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/uidgid.h \
    $(wildcard include/config/multiuser.h) \
    $(wildcard include/config/user/ns.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/highuid.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kmod.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/gfp.h \
    $(wildcard include/config/zone/dma.h) \
    $(wildcard include/config/zone/dma32.h) \
    $(wildcard include/config/numa.h) \
    $(wildcard include/config/deferred/struct/page/init.h) \
    $(wildcard include/config/pm/sleep.h) \
    $(wildcard include/config/cma.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/mmdebug.h \
    $(wildcard include/config/debug/vm.h) \
    $(wildcard include/config/debug/virtual.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/mmzone.h \
    $(wildcard include/config/force/max/zoneorder.h) \
    $(wildcard include/config/memory/isolation.h) \
    $(wildcard include/config/memcg.h) \
    $(wildcard include/config/zone/device.h) \
    $(wildcard include/config/memory/hotplug.h) \
    $(wildcard include/config/compaction.h) \
    $(wildcard include/config/flat/node/mem/map.h) \
    $(wildcard include/config/page/extension.h) \
    $(wildcard include/config/no/bootmem.h) \
    $(wildcard include/config/numa/balancing.h) \
    $(wildcard include/config/have/memory/present.h) \
    $(wildcard include/config/have/memoryless/nodes.h) \
    $(wildcard include/config/need/node/memmap/size.h) \
    $(wildcard include/config/have/memblock/node/map.h) \
    $(wildcard include/config/need/multiple/nodes.h) \
    $(wildcard include/config/have/arch/early/pfn/to/nid.h) \
    $(wildcard include/config/sparsemem/extreme.h) \
    $(wildcard include/config/holes/in/zone.h) \
    $(wildcard include/config/arch/has/holes/memorymodel.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/wait.h \
  arch/arm/include/generated/asm/current.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/current.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/wait.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/threads.h \
    $(wildcard include/config/nr/cpus.h) \
    $(wildcard include/config/base/small.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/numa.h \
    $(wildcard include/config/nodes/shift.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/nodemask.h \
    $(wildcard include/config/movable/node.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bitmap.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/string.h \
    $(wildcard include/config/binary/printf.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/string.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/string.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pageblock-flags.h \
    $(wildcard include/config/hugetlb/page.h) \
    $(wildcard include/config/hugetlb/page/size/variable.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/page-flags-layout.h \
  include/generated/bounds.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/memory_hotplug.h \
    $(wildcard include/config/memory/hotremove.h) \
    $(wildcard include/config/have/arch/nodedata/extension.h) \
    $(wildcard include/config/have/bootmem/info/node.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/notifier.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/errno.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/errno.h \
  arch/arm/include/generated/asm/errno.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/errno.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/errno-base.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/mutex.h \
    $(wildcard include/config/debug/mutexes.h) \
    $(wildcard include/config/mutex/spin/on/owner.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/osq_lock.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rwsem.h \
    $(wildcard include/config/rwsem/spin/on/owner.h) \
    $(wildcard include/config/rwsem/generic/spinlock.h) \
  arch/arm/include/generated/asm/rwsem.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/rwsem.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/srcu.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rcupdate.h \
    $(wildcard include/config/tiny/rcu.h) \
    $(wildcard include/config/tree/rcu.h) \
    $(wildcard include/config/preempt/rcu.h) \
    $(wildcard include/config/rcu/trace.h) \
    $(wildcard include/config/rcu/stall/common.h) \
    $(wildcard include/config/no/hz/full.h) \
    $(wildcard include/config/rcu/nocb/cpu.h) \
    $(wildcard include/config/tasks/rcu.h) \
    $(wildcard include/config/debug/objects/rcu/head.h) \
    $(wildcard include/config/hotplug/cpu.h) \
    $(wildcard include/config/prove/rcu.h) \
    $(wildcard include/config/rcu/boost.h) \
    $(wildcard include/config/rcu/nocb/cpu/all.h) \
    $(wildcard include/config/no/hz/full/sysidle.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/cpumask.h \
    $(wildcard include/config/cpumask/offstack.h) \
    $(wildcard include/config/debug/per/cpu/maps.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/completion.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/debugobjects.h \
    $(wildcard include/config/debug/objects.h) \
    $(wildcard include/config/debug/objects/free.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/ktime.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/jiffies.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/timex.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/timex.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/param.h \
  arch/arm/include/generated/asm/param.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/param.h \
    $(wildcard include/config/hz.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/param.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/timex.h \
  include/generated/timeconst.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/timekeeping.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rcutiny.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/workqueue.h \
    $(wildcard include/config/debug/objects/work.h) \
    $(wildcard include/config/freezer.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/timer.h \
    $(wildcard include/config/timer/stats.h) \
    $(wildcard include/config/debug/objects/timers.h) \
    $(wildcard include/config/no/hz/common.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/topology.h \
    $(wildcard include/config/use/percpu/numa/node/id.h) \
    $(wildcard include/config/sched/smt.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/smp.h \
    $(wildcard include/config/up/late/init.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/llist.h \
    $(wildcard include/config/arch/have/nmi/safe/cmpxchg.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/percpu.h \
    $(wildcard include/config/need/per/cpu/embed/first/chunk.h) \
    $(wildcard include/config/need/per/cpu/page/first/chunk.h) \
    $(wildcard include/config/have/setup/per/cpu/area.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/percpu.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/percpu.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/percpu-defs.h \
    $(wildcard include/config/page/table/isolation.h) \
    $(wildcard include/config/debug/force/weak/per/cpu.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/topology.h \
    $(wildcard include/config/arm/cpu/topology.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/topology.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/sysctl.h \
    $(wildcard include/config/sysctl.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rbtree.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/sysctl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/elf.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/elf.h \
    $(wildcard include/config/vdso.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/auxvec.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/auxvec.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/vdso_datapage.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/user.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/elf.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/elf-em.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kobject.h \
    $(wildcard include/config/uevent/helper.h) \
    $(wildcard include/config/debug/kobject/release.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/sysfs.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kernfs.h \
    $(wildcard include/config/kernfs.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/err.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/idr.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kobject_ns.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kref.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/moduleparam.h \
    $(wildcard include/config/alpha.h) \
    $(wildcard include/config/ia64.h) \
    $(wildcard include/config/ppc64.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/jump_label.h \
    $(wildcard include/config/jump/label.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/jump_label.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rbtree_latch.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/module.h \
    $(wildcard include/config/arm/unwind.h) \
    $(wildcard include/config/arm/module/plts.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/module.h \
    $(wildcard include/config/have/mod/arch/specific.h) \
    $(wildcard include/config/modules/use/elf/rel.h) \
    $(wildcard include/config/modules/use/elf/rela.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/platform_device.h \
    $(wildcard include/config/suspend.h) \
    $(wildcard include/config/hibernate/callbacks.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/device.h \
    $(wildcard include/config/debug/devres.h) \
    $(wildcard include/config/generic/msi/irq/domain.h) \
    $(wildcard include/config/pinctrl.h) \
    $(wildcard include/config/generic/msi/irq.h) \
    $(wildcard include/config/dma/cma.h) \
    $(wildcard include/config/of.h) \
    $(wildcard include/config/devtmpfs.h) \
    $(wildcard include/config/sysfs/deprecated.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/ioport.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/klist.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pinctrl/devinfo.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pinctrl/consumer.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/seq_file.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/fs.h \
    $(wildcard include/config/fs/posix/acl.h) \
    $(wildcard include/config/security.h) \
    $(wildcard include/config/cgroup/writeback.h) \
    $(wildcard include/config/ima.h) \
    $(wildcard include/config/fsnotify.h) \
    $(wildcard include/config/epoll.h) \
    $(wildcard include/config/file/locking.h) \
    $(wildcard include/config/quota.h) \
    $(wildcard include/config/fs/dax.h) \
    $(wildcard include/config/block.h) \
    $(wildcard include/config/migration.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/kdev_t.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/kdev_t.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/dcache.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rculist.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rculist_bl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/list_bl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/bit_spinlock.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/lockref.h \
    $(wildcard include/config/arch/use/cmpxchg/lockref.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/path.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/list_lru.h \
    $(wildcard include/config/memcg/kmem.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/shrinker.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/radix-tree.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pid.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/capability.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/capability.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/semaphore.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/fiemap.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/migrate_mode.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/percpu-rwsem.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/rcu_sync.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/blk_types.h \
    $(wildcard include/config/blk/cgroup.h) \
    $(wildcard include/config/blk/dev/integrity.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/fs.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/limits.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/ioctl.h \
  arch/arm/include/generated/asm/ioctl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/ioctl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/ioctl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/quota.h \
    $(wildcard include/config/quota/netlink/interface.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/percpu_counter.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/dqblk_xfs.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/dqblk_v1.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/dqblk_v2.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/dqblk_qtree.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/projid.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/quota.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/nfs_fs_i.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/fcntl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/fcntl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi/asm/fcntl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/asm-generic/fcntl.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/cred.h \
    $(wildcard include/config/debug/credentials.h) \
    $(wildcard include/config/keys.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/key.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/assoc_array.h \
    $(wildcard include/config/associative/array.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/selinux.h \
    $(wildcard include/config/security/selinux.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pinctrl/pinctrl-state.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pm.h \
    $(wildcard include/config/vt/console/sleep.h) \
    $(wildcard include/config/pm/clk.h) \
    $(wildcard include/config/pm/generic/domains.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/ratelimit.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/device.h \
    $(wildcard include/config/dmabounce.h) \
    $(wildcard include/config/iommu/api.h) \
    $(wildcard include/config/arm/dma/use/iommu.h) \
    $(wildcard include/config/arch/omap.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/pm_wakeup.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/mod_devicetable.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/uuid.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/uuid.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/interrupt.h \
    $(wildcard include/config/irq/forced/threading.h) \
    $(wildcard include/config/generic/irq/probe.h) \
    $(wildcard include/config/proc/fs.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/irqreturn.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/irqnr.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/irqnr.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/hardirq.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/ftrace_irq.h \
    $(wildcard include/config/ftrace/nmi/enter.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/vtime.h \
    $(wildcard include/config/virt/cpu/accounting/native.h) \
    $(wildcard include/config/virt/cpu/accounting/gen.h) \
    $(wildcard include/config/virt/cpu/accounting.h) \
    $(wildcard include/config/irq/time/accounting.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/context_tracking_state.h \
    $(wildcard include/config/context/tracking.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/static_key.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/hardirq.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/irq.h \
    $(wildcard include/config/sparse/irq.h) \
    $(wildcard include/config/multi/irq/handler.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/mach-anycloud/include/mach/irqs.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/irq_cpustat.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/hrtimer.h \
    $(wildcard include/config/high/res/timers.h) \
    $(wildcard include/config/time/low/res.h) \
    $(wildcard include/config/timerfd.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/timerqueue.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/io.h \
    $(wildcard include/config/have/arch/huge/vmap.h) \
    $(wildcard include/config/has/ioport/map.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/io.h \
    $(wildcard include/config/pci.h) \
    $(wildcard include/config/need/mach/io/h.h) \
    $(wildcard include/config/pcmcia/soc/common.h) \
    $(wildcard include/config/isa.h) \
    $(wildcard include/config/pccard.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/pci_iomap.h \
    $(wildcard include/config/no/generic/pci/ioport/map.h) \
    $(wildcard include/config/generic/pci/iomap.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/xen/xen.h \
    $(wildcard include/config/xen.h) \
    $(wildcard include/config/xen/dom0.h) \
    $(wildcard include/config/xen/pvh.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/asm-generic/io.h \
    $(wildcard include/config/generic/iomap.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/vmalloc.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/of.h \
    $(wildcard include/config/sparc.h) \
    $(wildcard include/config/of/dynamic.h) \
    $(wildcard include/config/attach/node.h) \
    $(wildcard include/config/detach/node.h) \
    $(wildcard include/config/add/property.h) \
    $(wildcard include/config/remove/property.h) \
    $(wildcard include/config/update/property.h) \
    $(wildcard include/config/no/change.h) \
    $(wildcard include/config/change/add.h) \
    $(wildcard include/config/change/remove.h) \
    $(wildcard include/config/of/resolve.h) \
    $(wildcard include/config/of/overlay.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/property.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/fwnode.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/of_device.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/cpu.h \
    $(wildcard include/config/pm/sleep/smp.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/node.h \
    $(wildcard include/config/memory/hotplug/sparse.h) \
    $(wildcard include/config/hugetlbfs.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/of_platform.h \
    $(wildcard include/config/of/address.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/clk.h \
    $(wildcard include/config/common/clk.h) \
    $(wildcard include/config/have/clk/prepare.h) \
    $(wildcard include/config/have/clk.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/delay.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/delay.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/iio/iio.h \
    $(wildcard include/config/debug/fs.h) \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/cdev.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/iio/types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/uapi/linux/iio/types.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/iio/machine.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/include/linux/iio/driver.h \
  /home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/kernel/arch/arm/mach-anycloud/include/mach/map.h \

/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o: $(deps_/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o)

$(deps_/home/flm/share/MEIOU/MO/AK37E_SDK_V1.05/os/driver_src/ak_saradc/ak_saradc.o):
