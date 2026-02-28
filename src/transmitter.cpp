#include "transmitter.h"
#include <random>
#include "../lib/fftw3.h"
#include <cmath>
#include <complex>
#include <iostream>


double Tsym = 1.0 / df;
double lambda = c0 / fc;

//QPSK符号
static cd qpsk(int b1, int b2){
    double re = (b1 == 0) ? -1.0 : 1.0;
    double im = (b2 == 0) ? -1.0 : 1.0;
    return cd(re, im) / sqrt(2.0);
}

static std::vector<cd> ifft(std::vector<cd>& in)
{
    int N = in.size();

    fftw_complex *a, *b;
    a = (fftw_complex*)fftw_malloc(sizeof(fftw_complex) * N);
    b = (fftw_complex*)fftw_malloc(sizeof(fftw_complex) * N);

    for(int i = 0; i < N; i++){
        a[i][0] = in[i].real();
        a[i][1] = in[i].imag();
    }

    auto p = fftw_plan_dft_1d(N,a,b,FFTW_BACKWARD,FFTW_ESTIMATE);
    fftw_execute(p);

    std::vector<cd> out(N);
    for(int i = 0; i < N; i++)
        out[i] = cd(b[i][0], b[i][1]) / (double)N;

    fftw_destroy_plan(p);
    fftw_free(a); fftw_free(b);
    return out;
}

std::vector<int> transmitter::generate_bits()
{
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(0,1);

    std::vector<int> bits(Nsc * Mofdm * bps);
    for(auto& b:bits) b = dis(gen);
    return bits;
}

std::vector<cd> transmitter::ofdm_modulate(const std::vector<int>& bits)
{
    std::vector<cd> tx;
    int idx = 0;

    for(int m = 0; m < Mofdm; m++)
    {
        std::vector<cd> freq(Nsc);
        for(int k = 0; k < Nsc; k++)
            freq[k] = qpsk(bits[idx++], bits[idx++]);

        auto time = ifft(freq);

        tx.insert(tx.end(), time.end() - Ncp, time.end());
        tx.insert(tx.end(), time.begin(), time.end());
    } 
    
    return tx;
   
}
 