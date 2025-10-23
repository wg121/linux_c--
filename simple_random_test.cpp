#include <iostream>
#include <random>
#include <vector>
#include <map>
#include <iomanip>
#include <chrono>

// 简化的随机数生成和校验程序
int main() {
    std::cout << "=== 简化随机数生成和校验程序 ===" << std::endl;
    
    // 创建随机数生成器
    std::mt19937_64 generator(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> dist(1, 10);
    
    // 生成100个随机数
    std::vector<int> numbers;
    for (int i = 0; i < 100; i++) {
        numbers.push_back(dist(generator));
    }
    
    // 显示前20个数字
    std::cout << "\n生成的100个1-10范围内的随机数:" << std::endl;
    std::cout << "前20个: ";
    for (int i = 0; i < 20; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << "..." << std::endl;
    
    // 统计分布
    std::map<int, int> frequency;
    for (int num : numbers) {
        frequency[num]++;
    }
    
    std::cout << "\n分布统计:" << std::endl;
    for (int i = 1; i <= 10; i++) {
        double percent = (frequency[i] * 100.0) / numbers.size();
        std::cout << "数字 " << i << ": " << std::setw(2) << frequency[i] 
                  << " 次 (" << std::fixed << std::setprecision(1) 
                  << percent << "%)" << std::endl;
    }
    
    // 简单验证
    std::cout << "\n验证结果:" << std::endl;
    bool isGood = true;
    for (int i = 1; i <= 10; i++) {
        double percent = (frequency[i] * 100.0) / numbers.size();
        if (percent < 5.0 || percent > 15.0) {
            isGood = false;
            break;
        }
    }
    
    if (isGood) {
        std::cout << "✓ 分布相对均匀，随机性良好" << std::endl;
    } else {
        std::cout << "✗ 分布不够均匀，可能需要更多样本" << std::endl;
    }
    
    return 0;
}