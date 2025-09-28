
// newton_fractal.ispc

// z^n
void complex_pow(float zx, float zy, uniform int n, float &result_re, float &result_im) {
    if (n == 0) {
        result_re = 1.0f;
        result_im = 0.0f;
        return;
    }
    
    if (n == 1) {
        result_re = zx;
        result_im = zy;
        return;
    }
    
    // Use iterative multiplication for z^n
    float temp_re = zx;
    float temp_im = zy;
    
    for (uniform int i = 1; i < n; ++i) {
        float new_re = temp_re * zx - temp_im * zy;
        float new_im = temp_re * zy + temp_im * zx;
        temp_re = new_re;
        temp_im = new_im;
    }
    
    result_re = temp_re;
    result_im = temp_im;
}

export void newton_fractal(
    uniform int size,
    uniform int maxIters,
    uniform float tolerance,
    uniform int rootsCount,
    uniform float rootsRe[],
    uniform float rootsIm[],
    uniform int coordsX[],
    uniform int coordsY[],
    uniform int output_roots[],
    uniform int output_iters[],
    uniform int width,
    uniform int height,
    uniform int n,
    uniform float min_re,
    uniform float max_re,
    uniform float min_im,
    uniform float max_im)
{
    foreach (idx = 0 ... size) {
        int i = coordsX[idx];
        int j = coordsY[idx];

        // X-axis = Re(z_n), Y-axis = Im(z_n)
        float scaleX = (max_re - min_re) / width;
        float scaleY = (max_im - min_im) / height;
        

        float zx = min_re + i * scaleX;
        
        float zy = min_im + (height - 1 - j) * scaleY; // Flip Y for standard plot orientation
        

        int iter = 0;
        int rootIndex = -1;
        float original_zx = zx;
        float original_zy = zy;

        // Newton's method iteration: z_{k+1} = z_k - f(z_k)/f'(z_k)
        for (; iter < maxIters; ++iter) {
            // Calculate z^n for f(z) = z^n - 1
            float zn_re, zn_im;
            complex_pow(zx, zy, n, zn_re, zn_im);
            
            // f(z) = z^n - 1
            float fx = zn_re - 1.0f;
            float fy = zn_im;

            // Calculate z^(n-1) for derivative f'(z) = n * z^(n-1)
            float zn1_re, zn1_im;
            complex_pow(zx, zy, n - 1, zn1_re, zn1_im);
            
            // f'(z) = n * z^(n-1)
            float dxz = n * zn1_re;
            float dyz = n * zn1_im;

            // Check for zero derivative
            float denom = dxz * dxz + dyz * dyz;
            if (denom < 1e-10f) break;

            // Newton step: z_{k+1} = z_k - f(z_k)/f'(z_k)
            float zx_new = zx - (fx * dxz + fy * dyz) / denom;
            float zy_new = zy - (fy * dxz - fx * dyz) / denom;

            // Check convergence to known roots (n-th roots of unity)
            for (int k = 0; k < rootsCount; ++k) {
                float dr = zx_new - rootsRe[k];
                float di = zy_new - rootsIm[k];
                if (dr * dr + di * di < tolerance * tolerance) {
                    rootIndex = k;
                    break;
                }
            }
            
            if (rootIndex != -1)
                break;

            zx = zx_new;
            zy = zy_new;
        }

        output_roots[idx] = rootIndex;
        output_iters[idx] = iter;
    }
}
