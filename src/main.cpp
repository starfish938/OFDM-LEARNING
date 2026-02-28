#include "../lib/fftw3.h"
#include "transmitter.h"
#include "channel.h"
#include "common.h"
#include "receiver.h"
#include "sensing.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <fstream>
#include <random>

int main(){
    std::ofstream rd_file("rd_map.csv");
   

    std::ofstream file("range_velocity.csv");
    file << "true_range,true_velocity,est_range,est_velocity\n";

    std::vector<double> test_ranges = {48.97, 61.23};
    std::vector<double> test_velocities = {0,11.34,15.78};

    for(double true_range : test_ranges)
    {
        for(double true_velocity : test_velocities)
        {
            std::cout << "\n========== Testing: Range=" << true_range 
                      << "m, Velocity=" << true_velocity << "m/s ==========" << std::endl;
            
            auto bits = transmitter::generate_bits();
            auto tx = transmitter::ofdm_modulate(bits);

            Target target{true_range, true_velocity, 1.0};

            std::vector<cd> rx;
            int sym_len = Nsc + Ncp;
            
            for(int m = 0; m < Mofdm; m++) {
                
                std::vector<cd> tx_sym(tx.begin() + m * sym_len,
                                       tx.begin() + (m + 1) * sym_len);
                
                
                auto rx_sym = channel::apply_with_target(tx_sym, 20, target, m);
                
               
                rx.insert(rx.end(), rx_sym.begin(), rx_sym.end());
            }
            
            std::cout << "Total rx size: " << rx.size() << std::endl;

            auto Z = receiver::get_Z_matrix(rx, tx);
            

            for(int k = 0; k < Nsc; k++) {
                for(int m = 0; m < Mofdm; m++) {
                    rd_file << Z[k][m].real() << "," << Z[k][m].imag();  // 实部,虚部
                    if(m < Mofdm-1) rd_file << ",";
                }
                rd_file << "\n";
            }
            double est_range = sensing::estimate_range(Z);
            double est_velocity = sensing::estimate_velocity(Z);

            file << true_range << ","
                 << true_velocity << ","
                 << est_range << ","
                 << est_velocity << "\n";

            
        }
    }
    rd_file.close();
    file.close();
    std::cout<<"CSV file generated.\n";
    return 0;

    
    
}
