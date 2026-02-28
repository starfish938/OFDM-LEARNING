#include "channel.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <fstream>
#include <random>

static std::vector<cd> convolution(const std::vector<cd>& x, const std::vector<cd>& h)
{
    int Nx = x.size();
    int Nh = h.size();
    std::vector<cd> y(Nx + Nh - 1, 0);

    for (int n = 0; n < Nx; n++)
        for (int k = 0; k < Nh; k++)
            y[n + k] += x[n] * h[k];

    return y;
}

std::vector<cd> channel::generate_channel()
{
    std::mt19937 gen(std::random_device{}());
    std::normal_distribution<> d(0,1);

    std::vector<cd> h(8,0);
    h[0] = cd(d(gen), d(gen)) / std::sqrt(2);
    h[3] = 0.5 * cd(d(gen), d(gen))/ std::sqrt(2);
    
   
    return h;
}

std::vector<cd> channel::apply(const std::vector<cd>& tx,
                               const std::vector<cd>& h,
                               double snr_dB)
{
    std::cout << "\napply channel:" << std::endl;
    std::cout << "tx.size: " << tx.size() << std::endl;
    std::cout << "SNR: " << snr_dB << " dB" << std::endl;
    
    // 检查输入信号
    if (tx.empty()) {
        std::cout << "Error!!empty!!" << std::endl;
        return std::vector<cd>();
    }
    
    // 计算输入信号功率
    double tx_power = 0;
    for (auto& s : tx) tx_power += std::norm(s);
    tx_power /= tx.size();
    
    
    auto y = convolution(tx,h);
    

    double power = 0;
    for(auto& s : y) power += std::norm(s);
    power /= y.size();
    

    double snr = std::pow(10.0, snr_dB / 10.0);
    double noise_p = power / snr;
    double sigma = std::sqrt(noise_p / 2);
    

    std::mt19937 gen(std::random_device{}());
    std::normal_distribution<> d(0, sigma);

    for(auto& s : y)
        s += cd(d(gen), d(gen));

    

    return y;
}

std::vector<cd> channel::apply_with_target(const std::vector<cd>& tx, 
                                           double snr_dB, 
                                           Target& target, 
                                           int symbol_idx)
{
    double Tofdm = Tsym + Tcp;
    std::cout << "\nApplying target channel:" << std::endl;
    std::cout << "Symbol index: " << symbol_idx << std::endl;
    
    
    double current_range = target.range + target.velocity * symbol_idx * Tofdm;
    std::cout << "Current range: " << current_range << " m" << std::endl;
    
    
    double tau = 2.0 * current_range / c0;           
    double fd = 2.0 * target.velocity / lambda;      
    
    std::cout << "Delay: " << tau*1e9 << " ns, Doppler: " << fd << " Hz" << std::endl;
    
    
    int delay_samples = static_cast<int>(round(tau * fs));
    std::cout << "Delay samples: " << delay_samples << std::endl;

    // 计算多普勒相位 - 对整个符号施加相同的相移
    double doppler_phase = 2.0 * M_PI * fd * symbol_idx * Tofdm;  // 每个符号的累积相位
    
   
    std::vector<cd> rx(tx.size(), 0.0);
    
     // 对整个符号施加相同的多普勒相移
    cd doppler_factor = std::exp(cd(0.0, doppler_phase));
    
    for(size_t i = 0; i < tx.size() - delay_samples; i++) {
        rx[i + delay_samples] = tx[i] * doppler_factor;  // 整个符号乘以相同的相移
    }
    
   
    double power = 0;
    for(auto& s : rx) power += std::norm(s);
    power /= rx.size();
    
    double snr = std::pow(10.0, snr_dB / 10.0);
    double noise_p = power / snr;
    double sigma = std::sqrt(noise_p / 2);
    
    std::mt19937 gen(std::random_device{}());
    std::normal_distribution<> d(0, sigma);
    
    for(auto& s : rx)
        s += cd(d(gen), d(gen));
    
    std::cout << "Output power: " << power << std::endl;
    std::cout << "Noise sigma: " << sigma << std::endl;
    
    return rx;
}