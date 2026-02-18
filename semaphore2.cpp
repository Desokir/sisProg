#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>

using namespace std;

counting_semaphore<3> parking(3);

class Car {
    string name;     
    string plate;     

public:
    Car(const string& n, const string& p) : name(n), plate(p) {}

  
    void park() const {
        using namespace chrono;

        cout << name << " [" << plate << "] подъехала к парковке.\n";

       
        parking.acquire();

        cout << ">>> " << name << " [" << plate << "] ПРИПАРКОВАЛАСЬ.\n";

        
        this_thread::sleep_for(seconds(1));

        cout << "<<< " << name << " [" << plate << "] уехала.\n";

       
        parking.release();
    }
};

int main() {

        Car.Car1("BMW", "AA0011aa"),
        Car.Car2("Audi", "BB2233hh"),
        Car.Car3("Toyota", "CC4455ah"),
        Car.Car4("Ford", "DD6677be"),
        Car.Car5("Honda", "EE8899bh"),
        Car.Car6("Tesla", "FF0001ff")
  

    vector<thread> threads;

    for (const auto& car : cars) {
        threads.emplace_back(&Car::park, &car);
    }

    for (auto& t : threads) {
        t.join();
    }

    cout << "\nПарковка свободна. Все машины обработаны.";


}

/*
Одновременно паркуются не более 3 машин, потому что семафор ограничивает доступ.
Остальные автомобили ожидают, пока кто‑то не вызовет parking.release().
Логика потоков полностью детерминирована, нет случайных задержек.
*/