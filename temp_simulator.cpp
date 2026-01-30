#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <ctime>

int main() {
    std::cout << "Симулятор датчика температуры запущен" << std::endl;
    std::cout << "Генерирует температуру каждые 2 секунды в файл sensor_data.txt" << std::endl;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(18.0, 30.0);
    
    while (true) {
        double temp = dis(gen);
        
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm;
        #ifdef _WIN32
            localtime_s(&tm, &t);
        #else
            localtime_r(&t, &tm);
        #endif
        
        char time_buf[20];
        std::strftime(time_buf, sizeof(time_buf), "%H:%M:%S", &tm);
        
        std::ofstream file("sensor_data.txt", std::ios::app);
        file << temp << std::endl;
        file.close();
        
        std::cout << "[" << time_buf << "] Сгенерировано: " << temp << "°C" << std::endl;
        
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    
    return 0;
}
