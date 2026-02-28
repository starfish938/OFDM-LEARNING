#include "sensing.h"
#include "common.h"
#include "../lib/fftw3.h"
#include <fstream>
#include <cmath>
#include <vector>
#include <complex>
#include <iostream>




static std::vector<cd> fft(const std::vector<cd>& input, bool inverse=false){
    int N = input.size();

    if (N == 0) {
        std::cout << "Error: FFT input is empty!" << std::endl;
        return std::vector<cd>();
    }

    fftw_complex *in, *out;
    in = (fftw_complex*) fftw_malloc(sizeof(fftw_complex)*N);
    out = (fftw_complex*) fftw_malloc(sizeof(fftw_complex)*N);

    for(int i=0;i<N;i++)
    {
        in[i][0] = input[i].real();
        in[i][1] = input[i].imag();
    }

    fftw_plan p;
    if(inverse)
        p = fftw_plan_dft_1d(N,in,out,FFTW_BACKWARD,FFTW_ESTIMATE);
    else
        p = fftw_plan_dft_1d(N,in,out,FFTW_FORWARD,FFTW_ESTIMATE);

    fftw_execute(p);

    std::vector<cd> result(N);
    for(int i=0;i<N;i++)
    {
        result[i] = cd(out[i][0],out[i][1]);
        if(inverse)
            result[i] /= N;
    }

    fftw_destroy_plan(p);
    fftw_free(in);
    fftw_free(out);

    return result;
}

double sensing:: estimate_range(std::vector<std::vector<cd>>& Z)
{
    std::cout << "\nRange estimation:" << std::endl;
    std::cout << "Z matrix size: " << Z.size() << "x" << Z[0].size() << std::endl;
    std::vector<double> range_profile(Nsc,0);

    for(int m = 0; m < Mofdm; m++)
    {
        std::vector<cd> col(Nsc);
        for(int k = 0;k < Nsc; k++)
            col[k] = Z[k][m];

        std::vector<cd> ifft_col = fft(col,true);

        for(int n = 0; n < Nsc; n++)
            range_profile[n] += abs(ifft_col[n]);
    }

    int max_idx = 0;
    double max_val = 0;
    for(int i = 0; i < Nsc; i++)
    {
        if(range_profile[i] > max_val)
        {
            max_val = range_profile[i];
            max_idx = i;
        }
    }

    std::cout << "Peak index: " << max_idx << ", value: " << max_val << std::endl;

    double tau = (double)max_idx / (Nsc*df);
    double range = c0 * tau / 2.0;
    std::cout << "Estimated range: " << range << " m" << std::endl;

    return range;
}

double sensing::estimate_velocity(std::vector<std::vector<cd>>& Z)
{
    std::cout << "\nVelocity estimation:" << std::endl;

    std::vector<double> doppler_profile(Mofdm,0);

    for(int k = 0; k < Nsc; k++)
    {
        std::vector<cd> row(Mofdm);
        for(int m = 0; m < Mofdm; m++)
            row[m] = Z[k][m];

        std::vector<cd> fft_row = fft(row,false);

        for(int p = 0; p < Mofdm; p++)
            doppler_profile[p] += abs(fft_row[p]);
    }

    int max_idx = 0;
    double max_val = 0;
    for(int i = 0; i < Mofdm; i++)
    {
        if(doppler_profile[i] > max_val)
        {
            max_val = doppler_profile[i];
            max_idx = i;
        }
    }

    std::cout << "Peak index: " << max_idx << ", value: " << max_val << std::endl;
    
    double fd = (double)max_idx / (Mofdm*Tsym);
    double velocity = lambda * fd / 2.0;

    std::cout << "Estimated velocity: " << velocity << " m/s" << std::endl;

    return velocity;
}