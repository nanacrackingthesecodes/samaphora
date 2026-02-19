#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>
using namespace std;
class Car{
  string model;
  string number;
  string color;
public:
  Car() {};
  Car(string m, string n, string c)
  {
    model = m;
    number = n;
    color = c;
  }
  string GetModel() const
  {
    return model;
  }
  string GetNumber() const
  {
    return number;
  }
  string GetColor() const
  {
    return color;
  }
};
std::counting_semaphore<3> parking(3);
void Park(Car car)
{
  using namespace std::chrono;
  std::cout << "car " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " pulled up and is trying to park...\n";
  parking.acquire();
  std::cout << "car " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " parked.\n";
  std::this_thread::sleep_for(seconds(2));
  std::cout << "car " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " left.\n";
  parking.release();
}
int main()
{
  setlocale(0, "ru");
  std::vector<thread> Cars;
  std::vector<Car> car;
  car.push_back(Car("Tesla", "A987B", "Pink"));
  car.push_back(Car("Toyota", "D5467E", "Black"));
  car.push_back(Car("MRCEDES", "B5467B", "White"));
  car.push_back(Car("BMW", "A5467A", "Gray"));
  car.push_back(Car("Ford", "A5467B", "Gray"));
  for (int i = 0; i < 5; ++i)
  {
    Cars.emplace_back(Park, car[i]);
  }
  for (auto& t : Cars)t.join();
  cout << "The pigsty is free" << endl;
  return 0;
}
