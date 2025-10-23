#include <iostream>
#include <random>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <cmath>

class RandomNumberGenerator {
private:
    std::mt19937_64 generator;
    std::uniform_int_distribution<int> int_dist;
    std::uniform_real_distribution<double> real_dist;
    
public:
    RandomNumberGenerator(int seed = std::chrono::steady_clock::now().time_since_epoch().count()) 
        : generator(seed), int_dist(1, 100), real_dist(0.0, 1.0) {}
    
    // 生成指定范围内的整数随机数
    int generateInt(int min = 1, int max = 100) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(generator);
    }
    
    // 生成指定范围内的浮点数随机数
    double generateDouble(double min = 0.0, double max = 1.0) {
        std::uniform_real_distribution<double> dist(min, max);
        return dist(generator);
    }
    
    // 生成指定数量的随机数
    std::vector<int> generateInts(int count, int min = 1, int max = 100) {
        std::vector<int> numbers;
        std::uniform_int_distribution<int> dist(min, max);
        
        for (int i = 0; i < count; i++) {
            numbers.push_back(dist(generator));
        }
        return numbers;
    }
    
    // 生成指定数量的浮点随机数
    std::vector<double> generateDoubles(int count, double min = 0.0, double max = 1.0) {
        std::vector<double> numbers;
        std::uniform_real_distribution<double> dist(min, max);
        
        for (int i = 0; i < count; i++) {
            numbers.push_back(dist(generator));
        }
        return numbers;
    }
};

class RandomNumberValidator {
public:
    // 统计分布验证
    static void validateDistribution(const std::vector<int>& numbers, int min, int max) {
        std::map<int, int> frequency;
        
        // 统计每个数字的出现频率
        for (int num : numbers) {
            frequency[num]++;
        }
        
        std::cout << "\n=== 分布统计验证 ===" << std::endl;
        std::cout << "数字范围: " << min << " - " << max << std::endl;
        std::cout << "总数量: " << numbers.size() << std::endl;
        std::cout << "期望频率: " << std::fixed << std::setprecision(2) 
                  << (100.0 / (max - min + 1)) << "%" << std::endl;
        
        std::cout << "\n各数字出现频率:" << std::endl;
        for (int i = min; i <= max; i++) {
            double freq = (frequency[i] * 100.0) / numbers.size();
            std::cout << std::setw(3) << i << ": " << std::setw(6) << frequency[i] 
                      << " 次 (" << std::setw(5) << std::fixed << std::setprecision(2) 
                      << freq << "%)" << std::endl;
        }
    }
    
    // 重复性检查
    static void checkDuplicates(const std::vector<int>& numbers) {
        std::map<int, int> frequency;
        int duplicates = 0;
        
        for (int num : numbers) {
            frequency[num]++;
            if (frequency[num] > 1) {
                duplicates++;
            }
        }
        
        std::cout << "\n=== 重复性检查 ===" << std::endl;
        std::cout << "总数字数: " << numbers.size() << std::endl;
        std::cout << "唯一数字数: " << frequency.size() << std::endl;
        std::cout << "重复数字数: " << duplicates << std::endl;
        std::cout << "重复率: " << std::fixed << std::setprecision(2) 
                  << (duplicates * 100.0 / numbers.size()) << "%" << std::endl;
    }
    
    // 序列性检查（检查是否有明显的模式）
    static void checkSequentialPattern(const std::vector<int>& numbers) {
        std::cout << "\n=== 序列模式检查 ===" << std::endl;
        
        int ascending = 0, descending = 0;
        for (size_t i = 1; i < numbers.size(); i++) {
            if (numbers[i] > numbers[i-1]) ascending++;
            else if (numbers[i] < numbers[i-1]) descending++;
        }
        
        std::cout << "上升序列: " << ascending << " 次" << std::endl;
        std::cout << "下降序列: " << descending << " 次" << std::endl;
        std::cout << "上升率: " << std::fixed << std::setprecision(2) 
                  << (ascending * 100.0 / (numbers.size() - 1)) << "%" << std::endl;
    }
    
    // 卡方检验（简化的随机性检验）
    static void chiSquareTest(const std::vector<int>& numbers, int min, int max) {
        std::map<int, int> observed;
        int n = numbers.size();
        int k = max - min + 1;  // 类别数
        double expected = (double)n / k;  // 期望频数
        
        // 统计观察频数
        for (int num : numbers) {
            observed[num]++;
        }
        
        // 计算卡方统计量
        double chi_square = 0.0;
        for (int i = min; i <= max; i++) {
            double obs = observed[i];
            chi_square += (obs - expected) * (obs - expected) / expected;
        }
        
        std::cout << "\n=== 卡方检验 ===" << std::endl;
        std::cout << "卡方统计量: " << std::fixed << std::setprecision(4) << chi_square << std::endl;
        std::cout << "自由度: " << (k - 1) << std::endl;
        std::cout << "期望频数: " << std::fixed << std::setprecision(2) << expected << std::endl;
        
        // 简化的判断（实际应用中需要查表）
        if (chi_square < k * 0.5) {
            std::cout << "结果: 分布相对均匀，随机性较好" << std::endl;
        } else if (chi_square < k * 1.5) {
            std::cout << "结果: 分布基本均匀，随机性一般" << std::endl;
        } else {
            std::cout << "结果: 分布不够均匀，随机性较差" << std::endl;
        }
    }
    
    // 浮点数随机性验证
    static void validateFloatDistribution(const std::vector<double>& numbers) {
        std::cout << "\n=== 浮点数分布验证 ===" << std::endl;
        
        double sum = 0.0;
        double sum_squares = 0.0;
        double min_val = *std::min_element(numbers.begin(), numbers.end());
        double max_val = *std::max_element(numbers.begin(), numbers.end());
        
        for (double num : numbers) {
            sum += num;
            sum_squares += num * num;
        }
        
        double mean = sum / numbers.size();
        double variance = (sum_squares / numbers.size()) - (mean * mean);
        double std_dev = std::sqrt(variance);
        
        std::cout << "数量: " << numbers.size() << std::endl;
        std::cout << "最小值: " << std::fixed << std::setprecision(6) << min_val << std::endl;
        std::cout << "最大值: " << std::fixed << std::setprecision(6) << max_val << std::endl;
        std::cout << "平均值: " << std::fixed << std::setprecision(6) << mean << " (期望: 0.5)" << std::endl;
        std::cout << "标准差: " << std::fixed << std::setprecision(6) << std_dev << " (期望: ~0.289)" << std::endl;
        
        // 检查是否接近均匀分布
        if (std::abs(mean - 0.5) < 0.05 && std::abs(std_dev - 0.289) < 0.05) {
            std::cout << "结果: 分布接近均匀分布，随机性良好" << std::endl;
        } else {
            std::cout << "结果: 分布偏离均匀分布，需要进一步检查" << std::endl;
        }
    }
};

int main() {
    std::cout << "=== 随机数生成和校验程序 ===" << std::endl;
    
    // 创建随机数生成器
    RandomNumberGenerator rng;
    
    // 生成整数随机数
    std::cout << "\n1. 生成 1000 个 1-10 范围内的整数随机数:" << std::endl;
    std::vector<int> intNumbers = rng.generateInts(1000, 1, 10);
    
    // 显示前20个数字
    std::cout << "前20个数字: ";
    for (int i = 0; i < 20 && i < intNumbers.size(); i++) {
        std::cout << intNumbers[i] << " ";
    }
    std::cout << "..." << std::endl;
    
    // 验证整数随机数
    RandomNumberValidator::validateDistribution(intNumbers, 1, 10);
    RandomNumberValidator::checkDuplicates(intNumbers);
    RandomNumberValidator::checkSequentialPattern(intNumbers);
    RandomNumberValidator::chiSquareTest(intNumbers, 1, 10);
    
    // 生成浮点数随机数
    std::cout << "\n\n2. 生成 10000 个 0-1 范围内的浮点数随机数:" << std::endl;
    std::vector<double> doubleNumbers = rng.generateDoubles(10000, 0.0, 1.0);
    
    // 显示前10个数字
    std::cout << "前10个数字: ";
    for (int i = 0; i < 10 && i < doubleNumbers.size(); i++) {
        std::cout << std::fixed << std::setprecision(6) << doubleNumbers[i] << " ";
    }
    std::cout << "..." << std::endl;
    
    // 验证浮点数随机数
    RandomNumberValidator::validateFloatDistribution(doubleNumbers);
    
    // 生成更大范围的随机数进行测试
    std::cout << "\n\n3. 生成 5000 个 1-100 范围内的整数随机数:" << std::endl;
    std::vector<int> largeRangeNumbers = rng.generateInts(5000, 1, 100);
    
    RandomNumberValidator::validateDistribution(largeRangeNumbers, 1, 100);
    RandomNumberValidator::checkDuplicates(largeRangeNumbers);
    RandomNumberValidator::chiSquareTest(largeRangeNumbers, 1, 100);
    
    // 测试不同种子的效果
    std::cout << "\n\n4. 使用不同种子测试随机性:" << std::endl;
    RandomNumberGenerator rng1(12345);
    RandomNumberGenerator rng2(54321);
    
    std::vector<int> numbers1 = rng1.generateInts(100, 1, 10);
    std::vector<int> numbers2 = rng2.generateInts(100, 1, 10);
    
    std::cout << "种子12345的前10个数字: ";
    for (int i = 0; i < 10; i++) {
        std::cout << numbers1[i] << " ";
    }
    std::cout << std::endl;
    
    std::cout << "种子54321的前10个数字: ";
    for (int i = 0; i < 10; i++) {
        std::cout << numbers2[i] << " ";
    }
    std::cout << std::endl;
    
    std::cout << "\n=== 程序结束 ===" << std::endl;
    return 0;
}