#include <stdio.h>
#include <math.h>
#include "types.h"
#include <string.h>

void hsv_to_rgb(f32 h, f32 s, f32 v, i32 *r, i32 *g, i32 *b) {
    f32 f = h * 6.0f;
    i32 i = (i32)f;
    f32 p = v * (1.0f - s);
    f32 q = v * (1.0f - s * (f - i));
    f32 t = v * (1.0f - s * (1.0f - (f - i)));
    f32 rf, gf, bf;
    switch (i % 6) {
        case 0: rf = v; gf = t; bf = p; break;
        case 1: rf = q; gf = v; bf = p; break;
        case 2: rf = p; gf = v; bf = t; break;
        case 3: rf = p; gf = q; bf = v; break;
        case 4: rf = t; gf = p; bf = v; break;
        case 5: rf = v; gf = p; bf = q; break;
    }
    *r = (i32)(rf * 255); *g = (i32)(gf * 255); *b = (i32)(bf * 255);
}





int main() {
    const i32 width = 800, height = 800;
    
    char* file_name = "./imgs/domain.ppm";

    FILE* f = fopen(file_name, "w");
    fprintf(f, "P3\n%d %d\n255\n", width, height);
for (i32 i = 0; i < height; i++) {
    for (i32 j = 0; j < width; j++) {
        f32 x = (j - width/2.0f) / (width/4.0f);
        f32 y = (i - height/2.0f) / (height/4.0f);

        f32 r_orig = sqrtf(x*x + y*y) + 1e-9f;
        f32 theta_orig = atan2f(y, x);
        
        // Safety check 1: log(0)
        f32 re_out = logf(r_orig);
        f32 im_out = theta_orig;

        f32 r_final = sqrtf(re_out*re_out + im_out*im_out);
        f32 theta_final = atan2f(im_out, re_out);

        i32 pr = 0, pg = 0, pb = 0;

        // Safety check 2: isfinite() handles both Inf and NaN
        if (isfinite(r_final) && isfinite(theta_final)) {
            f32 hue = (theta_final + M_PI) / (2.0f * M_PI);
            
            // Safety check 3: avoid pow(negative, fractional)
            f32 s_val = sinf(2.0f * M_PI * r_final);
            f32 val = 0.5f + 0.5f * powf(fabsf(s_val), 0.2f); 

            hsv_to_rgb(hue, 0.8f, val, &pr, &pg, &pb);
        }

        fprintf(f, "%d %d %d ", pr, pg, pb);
    }
    fprintf(f, "\n");
}
    fclose(f);
    return 0;
}
