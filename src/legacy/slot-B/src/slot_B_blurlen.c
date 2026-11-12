struct Object {char prefix[0xafc];float blur_length,blur_inverse;};
void SetBlurLen(struct Object *o,float length){o->blur_length=length;o->blur_inverse=1.0f/length;}
