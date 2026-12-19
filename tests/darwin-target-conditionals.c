#include <TargetConditionals.h>
#include <TargetConditionals.h>

#if !TARGET_OS_MAC || !TARGET_OS_OSX || TARGET_OS_EMBEDDED || TARGET_OS_MACCATALYST || TARGET_OS_IPHONE || TARGET_OS_IOS || TARGET_OS_SIMULATOR || TARGET_OS_WINDOWS || TARGET_OS_LINUX
#error incorrect desktop target macros
#endif
#if !TARGET_RT_64_BIT || !TARGET_RT_LITTLE_ENDIAN || TARGET_RT_BIG_ENDIAN || !TARGET_RT_MAC_MACHO || TARGET_RT_MAC_CFM
#error incorrect desktop runtime macros
#endif
#if defined(__aarch64__)
#if !TARGET_CPU_ARM64 || TARGET_CPU_ARM || TARGET_CPU_X86_64 || TARGET_CPU_X86 || !TARGET_ABI_USES_IOS_VALUES
#error incorrect ARM64 SDK target macros
#endif
#else
#if TARGET_CPU_ARM64 || TARGET_CPU_ARM || !TARGET_CPU_X86_64 || TARGET_CPU_X86 || TARGET_ABI_USES_IOS_VALUES
#error incorrect x86_64 SDK target macros
#endif
#endif

int main(void) {
    return !(TARGET_OS_OSX == 1 && TARGET_OS_MACCATALYST == 0 &&
             TARGET_CPU_ARM64 + TARGET_CPU_X86_64 == 1 && TARGET_RT_64_BIT == 1);
}
