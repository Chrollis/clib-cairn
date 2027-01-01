#ifndef CC_COMPILER_H
#define CC_COMPILER_H

#if defined(__clang__)
#define CC_INLINE \
    static inline __attribute__((always_inline))
#define CC_NORETURN __attribute__((noreturn))
#elif defined(_MSC_VER)
#define CC_INLINE static __forceinline
#define CC_NORETURN __declspec(noreturn)
#elif defined(__GNUC__)
#define CC_INLINE \
    static inline __attribute__((always_inline))
#define CC_NORETURN __attribute__((noreturn))
#else
#define CC_INLINE static inline
#define CC_NORETURN _Noreturn
#endif

#endif /* CC_COMPILER_H */
