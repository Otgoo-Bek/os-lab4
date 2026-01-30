#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>

struct Measurement {
    std::string timestamp;
    double temperature;
};

std::string get_timestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm;
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buffer[100];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm);
    return std::string(buffer);
}

void log_raw(const std::string& timestamp, double temp) {
    std::ofstream file("raw_log.txt", std::ios::app);
    file << timestamp << " " << std::fixed << std::setprecision(1) << temp << std::endl;
    file.close();
}

void log_hourly(const std::string& hour_stamp, double avg_temp) {
    std::ofstream file("hourly_log.txt", std::ios::app);
    file << hour_stamp << " " << std::fixed << std::setprecision(1) << avg_temp << std::endl;
    file.close();
}

void log_daily(const std::string& date_stamp, double avg_temp) {
    std::ofstream file("daily_log.txt", std::ios::app);
    file << date_stamp << " " << std::fixed << std::setprecision(1) << avg_temp << std::endl;
    file.close();
}

void cleanup_log(const std::string& filename, size_t max_lines) {
    std::vector<std::string> lines;
    std::ifstream infile(filename);
    std::string line;
    while (std::getline(infile, line)) {
        lines.push_back(line);
    }
    infile.close();
    if (lines.size() > max_lines) {
        lines.erase(lines.begin(), lines.begin() + (lines.size() - max_lines));
        std::ofstream outfile(filename);
        for (const auto& l : lines) {
            outfile << l << std::endl;
        }
        outfile.close();
    }
}

bool parse_measurement(const std::string& line, Measurement& m) {
    std::istringstream iss(line);
    if (!(iss >> m.timestamp >> m.temperature)) {
        return false;
    }
    return true;
}

double calculate_average(const std::vector<Measurement>& measurements) {
    if (measurements.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& m : measurements) {
        sum += m.temperature;
    }
    return sum / measurements.size();
}

int main() {
    std::cout << "Программа чтения температуры запущена" << std::endl;
    std::cout << "Читает данные из файла sensor_data.txt" << std::endl;
    
    std::string last_hour = "";
    std::string last_day = "";
    std::vector<Measurement> hourly_measurements;
    std::vector<Measurement> daily_measurements;
    
    while (true) {
        std::string timestamp = get_timestamp();
        
        std::ifstream sensor_file("sensor_data.txt");
        std::string last_line;
        std::string line;
        while (std::getline(sensor_file, line)) {
            if (!line.empty()) last_line = line;
        }
        sensor_file.close();
        
        if (!last_line.empty()) {
            double temp = std::stod(last_line);
            Measurement m;
            m.timestamp = timestamp;
            m.temperature = temp;
            
            log_raw(timestamp, temp);
            hourly_measurements.push_back(m);
            daily_measurements.push_back(m);
            
            std::cout << "[" << timestamp << "] " << temp << "C" << std::endl;
            
            std::string current_hour = timestamp.substr(0, 13);
            std::string current_day = timestamp.substr(0, 10);
            
            if (!last_hour.empty() && current_hour != last_hour) {
                double avg = calculate_average(hourly_measurements);
                log_hourly(last_hour + ":00", avg);
                std::cout << "[HOUR] " << last_hour << ":00 = " << avg << "C" << std::endl;
                hourly_measurements.clear();
                cleanup_log("hourly_log.txt", 720);
            }
            last_hour = current_hour;
            
            if (!last_day.empty() && current_day != last_day) {
                double avg = calculate_average(daily_measurements);
log_daily(last_day, avg);
                std::cout << "[DAY] " << last_day << " = " << avg << "C" << std::endl;
                daily_measurements.clear();
                cleanup_log("daily_log.txt", 365);
            }
            last_day = current_day;
        }
        
        cleanup_log("raw_log.txt", 43200);
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    
    return 0;
}
