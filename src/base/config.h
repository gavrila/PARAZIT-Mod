#ifndef BASE_CONFIG_H
#define BASE_CONFIG_H

///////////////////////////////////////////////////////////////////////////////

#if defined( PARAZIT_LINUX ) || defined( PARAZIT_LINUX64 ) || defined( PARAZIT_LINUX_AARCH64 )
#    include <base/linux/public.h>
#elif defined( PARAZIT_MINGW ) || defined( PARAZIT_MINGW64 )
#    include <base/mingw/public.h>
#elif defined( PARAZIT_OSX ) || defined( PARAZIT_OSX64 ) || defined( PARAZIT_OSX_ARM64 )
#    include <base/osx/public.h>
#elif defined( PARAZIT_WINDOWS ) || defined( PARAZIT_WINDOWS64 )
#    include <base/windows/public.h>
#elif defined( PARAZIT_ANDROID_ARM64 ) || defined( PARAZIT_ANDROID_ARMV7A ) || defined( PARAZIT_ANDROID_X86_64 ) || defined( PARAZIT_ANDROID_X86 )
#    include <base/linux/public.h>
#elif defined( PARAZIT_WASM ) || defined( __EMSCRIPTEN__ )
#    include <base/linux/public.h>
#else
#    error "PARAZIT platform is not defined."
#endif

///////////////////////////////////////////////////////////////////////////////

#if defined( __i386__ )
#    define PARAZIT_LITTLE_ENDIAN
#elif defined( __x86_64__ ) || defined( _M_X64 )
#    define PARAZIT_LITTLE_ENDIAN
#elif defined( __aarch64__ ) || defined( __arm64__ )
#    define PARAZIT_LITTLE_ENDIAN
#elif  defined( __ppc__ )
#    define PARAZIT_BIG_ENDIAN
#else
#    define PARAZIT_LITTLE_ENDIAN
#endif

///////////////////////////////////////////////////////////////////////////////

#if defined( __GNUC__ ) || defined( __clang__ )
#    define PARAZIT_FUNCTION __PRETTY_FUNCTION__
#elif defined( _MSC_VER )
#    define PARAZIT_FUNCTION __FUNCTION__
#else
#    define PARAZIT_FUNCTION __FUNCTION__
#endif

///////////////////////////////////////////////////////////////////////////////

#define USE_MDXFILE

///////////////////////////////////////////////////////////////////////////////

#endif // BASE_CONFIG_H
