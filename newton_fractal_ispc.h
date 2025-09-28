#ifndef NEWTON_FRACTAL_ISPC_H
#define NEWTON_FRACTAL_ISPC_H

extern "C" {
void newton_fractal(
    int size,
    int maxIters,
    float tolerance,
    int rootsCount,
    const float *rootsRe,
    const float *rootsIm,
    const int *coordsX,
    const int *coordsY,
    int *output_roots,
    int *output_iters,
    int width,
    int height,
    int n,
    float min_re,
    float max_re,
    float min_im,
    float max_im);
}

#endif
