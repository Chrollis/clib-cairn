#ifndef CC_EXCEPTION_H
#define CC_EXCEPTION_H

typedef enum CCException {
    CC_OK = 0,
    CC_BAD_ALLOC,
    CC_OUT_OF_RANGE,
    CC_LENGTH_ERROR,
} CCException;

#endif /* CC_EXCEPTION_H */
