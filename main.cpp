#include <iostream>
#include "../includes/bidirectional_list.h"
#include "../includes/fixed_block_memory_resource.h"

struct ComplexType {
    double x, y;
    
    ComplexType(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        return os << "(" << obj.x << ", " << obj.y << ")";
    }
    
    friend std::istream& operator>>(std::istream& is, ComplexType& obj) {
        std::cout << "Enter x and y: ";
        is >> obj.x >> obj.y;
        return is;
    }
};

template<typename T>
void list_operations() {
    const size_t MEMORY_SIZE = 1024 * 1024;
    fixed_block_memory_resource fixed_resource(MEMORY_SIZE);
    bidirectional_list<T> list(&fixed_resource);
    
    int choice;
    T value;
    
    do {
        std::cout << "\n--- " << typeid(T).name() << " List Operations ---\n";
        std::cout << "1. Push back\n";
        std::cout << "2. Push front\n";
        std::cout << "3. Pop back\n";
        std::cout << "4. Pop front\n";
        std::cout << "5. Print list\n";
        std::cout << "6. Clear list\n";
        std::cout << "7. Back to main menu\n";
        std::cout << "Choose: ";
        std::cin >> choice;
        
        switch(choice) {
            case 1:
                std::cout << "Enter value: ";
                std::cin >> value;
                list.push_back(value);
                std::cout << "Added: " << value << std::endl;
                break;
                
            case 2:
                std::cout << "Enter value: ";
                std::cin >> value;
                list.push_front(value);
                std::cout << "Added: " << value << std::endl;
                break;
                
            case 3:
                if (!list.empty()) {
                    std::cout << "Popped back: " << list.back() << std::endl;
                    list.pop_back();
                } else {
                    std::cout << "List is empty!\n";
                }
                break;
                
            case 4:
                if (!list.empty()) {
                    std::cout << "Popped front: " << list.front() << std::endl;
                    list.pop_front();
                } else {
                    std::cout << "List is empty!\n";
                }
                break;
                
            case 5:
                if (list.empty()) {
                    std::cout << "List is empty!\n";
                } else {
                    std::cout << "List: ";
                    for (const auto& item : list) {
                        std::cout << item << " ";
                    }
                    std::cout << "\nSize: " << list.size() << std::endl;
                }
                break;
                
            case 6:
                list.clear();
                std::cout << "List cleared!\n";
                break;
                
            case 7:
                return;
                
            default:
                std::cout << "Invalid choice!\n";
        }
    } while (true);
}

void demo_automatic() {
    std::cout << "\n=== Automatic Demo ===\n";
    
    const size_t MEMORY_SIZE = 1024 * 1024;
    fixed_block_memory_resource fixed_resource(MEMORY_SIZE);
    
    std::cout << "1. Int list demo:\n";
    bidirectional_list<int> int_list(&fixed_resource);
    for (int i = 1; i <= 5; ++i) {
        int_list.push_back(i * 10);
    }
    std::cout << "Contents: ";
    for (const auto& item : int_list) {
        std::cout << item << " ";
    }
    std::cout << "\nSize: " << int_list.size() << std::endl;
    
    std::cout << "\n2. ComplexType list demo:\n";
    bidirectional_list<ComplexType> complex_list(&fixed_resource);
    complex_list.emplace_back(1.1, 2.2);
    complex_list.emplace_back(3.3, 4.4);
    complex_list.emplace_back(5.5, 6.6);
    
    for (const auto& item : complex_list) {
        std::cout << "  " << item << std::endl;
    }
    std::cout << "Size: " << complex_list.size() << std::endl;
}

int main() {
    int choice;
    
    do {
        std::cout << "\n=== Bidirectional List Demo ===\n";
        std::cout << "1. Work with int list\n";
        std::cout << "2. Work with ComplexType list\n";
        std::cout << "3. Automatic demo\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;
        
        switch(choice) {
            case 1:
                list_operations<int>();
                break;
            case 2:
                list_operations<ComplexType>();
                break;
            case 3:
                demo_automatic();
                break;
            case 4:
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
    } while (choice != 4);
    
    return 0;
}