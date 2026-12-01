#include <iostream>
#include <memory>
#include <string>
#include "Warehouse.h"
#include "ElectronicsFactory.h"
#include "ClothingFactory.h"
#include "FoodFactory.h"
#ifdef _WIN32
#include <windows.h>
#endif

static int nextId = 1;
static int genId() { return nextId++; }

int main() {
    
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    try {
        std::cout << "=== Сценарий 1: Создание склада и добавление товаров ===\n";
        Warehouse mainWarehouse(5);

        ElectronicsFactory phoneFactory(ElectronicsFactory::Type::Smartphone);
        ElectronicsFactory laptopFactory(ElectronicsFactory::Type::Laptop);
        ClothingFactory tshirtFactory(ClothingFactory::Type::TShirt);
        FoodFactory milkFactory(FoodFactory::Type::Milk);
        FoodFactory breadFactory(FoodFactory::Type::Bread);

        int idPhone = genId();
        int idLaptop = genId();
        int idShirt = genId();
        int idMilk = genId();

        mainWarehouse.addProduct(phoneFactory.createProduct(idPhone, "Galaxy S24", 799.0, 10, 180));
        mainWarehouse.addProduct(laptopFactory.createProduct(idLaptop, "MacBook Air", 1299.0, 3, 1240));
        mainWarehouse.addProduct(tshirtFactory.createProduct(idShirt, "Basic T-Shirt", 19.99, 50, 200));
        mainWarehouse.addProduct(milkFactory.createProduct(idMilk, "Milk 1L", 1.5, 100, 1000));

        mainWarehouse.printAll();

        std::cout << "\n=== Сценарий 2: Итерация + изменение товаров ===\n";
        for (auto& p : mainWarehouse) {
            if (p.getCategory() == "food")
                p.changeQuantity(-5);
        }
        std::cout << "После изменения остатков:\n";
        mainWarehouse.printAll();

                std::cout << "\n=== Сценарий 3: Поиск и удаление ===\n";
        if (auto* found = mainWarehouse.findById(idLaptop)) {
            std::cout << "Найден: "; 
            found->printInfo();
        }

        auto electronics = mainWarehouse.findByCategory("electronics");
        std::cout << "Электроники на складе: " << electronics.size() << "\n";

        auto cheap = mainWarehouse.findByPriceRange(0.0, 100.0);
        std::cout << "Товаров дешевле 100: " << cheap.size() << "\n";

        mainWarehouse.removeById(idMilk);
        std::cout << "После удаления Milk:\n";
        mainWarehouse.printAll();
        std::cout << "\n=== Сценарий 4: Глубокое копирование ===\n";
        Warehouse copyWarehouse = mainWarehouse;
        copyWarehouse.findById(idPhone)->setPrice(Price(699.0));

        std::cout << "Оригинал:\n";  mainWarehouse.printAll();
        std::cout << "Копия:\n";     copyWarehouse.printAll();

        std::cout << "\n=== Сценарий 5: Перемещение ===\n";
        Warehouse movedWarehouse = std::move(copyWarehouse);
        std::cout << "После перемещения, movedWarehouse.size()="
                  << movedWarehouse.size() << "\n";
        std::cout << "copyWarehouse.size()=" << copyWarehouse.size() << "\n";

        std::cout << "\n=== Сценарий 6: Превышение лимита ===\n";
        try {
            mainWarehouse.addProduct(breadFactory.createProduct(
                genId(), "Bread", 2.0, 50, 400));
            mainWarehouse.addProduct(breadFactory.createProduct(
                genId(), "Bread 2", 2.0, 50, 400)); // уже 5/5
        } catch (const std::exception& e) {
            std::cout << "Ожидаемое исключение: " << e.what() << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}