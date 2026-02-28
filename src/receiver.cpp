#include "receiver.h"
#include "../lib/fftw3.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <fstream>
#include <random>

static std::vector<cd> fft(std::vector<cd>& in)
{
    int N = in.size();
    fftw_complex *a, *b;
    a=(fftw_complex*)fftw_malloc(sizeof(fftw_complex)*N);
    b=(fftw_complex*)fftw_malloc(sizeof(fftw_complex)*N);

    for(int i = 0; i < N; i++){
        a[i][0] = in[i].real();
        a[i][1] = in[i].imag();
    }

    auto p = fftw_plan_dft_1d(N, a, b, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(p);

    std::vector<cd> out(N);
    for(int i = 0; i < N; i++)
        out[i] = cd(b[i][0], b[i][1]);

    fftw_destroy_plan(p);
    fftw_free(a); fftw_free(b);
    return out;
}

double receiver::process(const std::vector<cd>& rx,
                         const std::vector<int>& tx_bits,
                         const std::vector<cd>& h)
{
    std::cout << "\nreceiver process examine" << std::endl;
    std::cout << "rxsize: " << rx.size() << std::endl;
    std::cout << "txbits: " << tx_bits.size() << std::endl;
    std::cout << "hsize: " << h.size() << std::endl;

     // 检查输入
    if (rx.empty() || tx_bits.empty()) {
        std::cout << "Error!empty" << std::endl;
        return 1.0;
    }
    
    // 检查接收信号功率
    double rx_power = 0;
    for (const auto& s : rx) rx_power += std::norm(s);
    rx_power /= rx.size();
    
    std::vector<int> rx_bits;
    int sym_len = Nsc + Ncp;
    

    for(int m = 0; m < Mofdm; m++)
    {
        std::vector<cd> sym(rx.begin() + m * sym_len + Ncp,
                            rx.begin() + m * sym_len + sym_len);

        auto Y = fft(sym);

        // 检查提取的符号
        


        for(int k = 0; k < Nsc; k++)
        {
            cd H = (k<h.size()) ? h[k] : cd(1,0);
            cd X = Y[k] / H;

            rx_bits.push_back(X.real() > 0 ? 1 : 0);
            rx_bits.push_back(X.imag() > 0 ? 1 : 0);
        }
    }

    
    
    

    int err = 0;
    for(size_t i = 0; i < tx_bits.size(); i++)
        if(tx_bits[i] != rx_bits[i]) err++;
    
    double ber = double(err) / tx_bits.size();
    
    return ber;

    
}

std::vector<std::vector<cd>>
receiver::get_Z_matrix(const std::vector<cd>& rx,
                       const std::vector<cd>& tx_time)
{
    std::cout << "\nZ matrix examine:" << std::endl;
    std::cout << "rxsize: " << rx.size() << std::endl;
    std::cout << "txsize: " << tx_time.size() << std::endl;
    
    int sym_len = Nsc + Ncp;
    std::vector<std::vector<cd>>Z(Nsc, std::vector<cd>(Mofdm));

    // 截取接收信号到与发射信号相同长度
    std::vector<cd> rx_aligned(rx.begin(), rx.begin() + tx_time.size());
    
    // 检查长度匹配
    if (rx.size() != tx_time.size()) {
        std::cout << "Warning! length mismatch! Using aligned rx of size: " << rx_aligned.size() << std::endl;
    }
    
    int valid_symbols = 0;

    for(int m = 0; m < Mofdm; m++){
        std::vector<cd> rx_sym(
            rx_aligned.begin() + m * sym_len + Ncp,
            rx_aligned.begin() + m * sym_len + sym_len);
        std::vector<cd> tx_sym(
            tx_time.begin() + m * sym_len + Ncp,
            tx_time.begin() + m * sym_len + sym_len);

        auto Y = fft(rx_sym);
        auto X = fft(tx_sym);

        for(int k = 0; k < Nsc; k++){
            if(std::abs(X[k]) > 1e-12) {
                Z[k][m] = Y[k] / X[k];
                valid_symbols++;  // 添加这一行
            }
            else
                Z[k][m] = 0;
        }
    }
    
    
    return Z;
}