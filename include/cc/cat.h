#ifndef CC_CAT_H
#define CC_CAT_H

#define CC_CAT(a, b) CC_CAT_I(a, b)
#define CC_CAT_I(a, b) a##b

#endif /* CC_CAT_H */