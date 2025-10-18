#include <vector>
#include <list>
#include <iostream>

int main(int, char**) {
    std::cout << "=== Демонстрация работы с контейнерами ===" << std::endl;
    
    std::cout << "\n--- std::vector ---" << std::endl;
    std::vector<int> vec;
    
    for (int i = 1; i <= 5; ++i) {
        vec.push_back(i);
        std::cout << "Добавлен элемент: " << i << ", размер: " << vec.size() << std::endl;
    }
    
    std::cout << "Первый элемент: " << vec.front() << std::endl;
    std::cout << "Последний элемент: " << vec.back() << std::endl;
    std::cout << "Элемент по индексу 2: " << vec[2] << std::endl;
    
    vec.pop_back();
    std::cout << "После удаления последнего элемента, размер: " << vec.size() << std::endl;
    
    std::cout << "\n--- std::list ---" << std::endl;
    std::list<std::string> lst;
    
    lst.push_back("первый");
    lst.push_front("нулевой");
    lst.push_back("второй");
    lst.push_front("минус первый");
    
    std::cout << "Размер списка: " << lst.size() << std::endl;
    std::cout << "Первый элемент: " << lst.front() << std::endl;
    std::cout << "Последний элемент: " << lst.back() << std::endl;
    
    std::cout << "Все элементы списка: ";
    for (const auto& item : lst) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    lst.pop_front();
    lst.pop_back();
    std::cout << "После удаления первого и последнего элементов, размер: " << lst.size() << std::endl;
    
    std::cout << "\n=== Демонстрация завершена ===" << std::endl;
    return 0;
}
