/**
 * @file main.cpp
 * @brief Главный файл программы для работы с расписанием
 * @author Ваше Имя
 * @date 2024
 * 
 * Содержит реализацию методов классов и пользовательский интерфейс
 */

 #include "TimeSchedule.h"
 #include <iostream>
 #include <iomanip>
 
 using namespace std;
 
 int Time::count = 0;
 
 /**
  * @brief Конструктор Time по умолчанию
  */
 Time::Time() : hours(0), minutes(0), seconds(0) {
     count++;
 }
 
 /**
  * @brief Параметрический конструктор Time
  * @param h Часы
  * @param m Минуты  
  * @param s Секунды
  */
 Time::Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) {
     if (seconds >= 60) {
         minutes += seconds / 60;
         seconds = seconds % 60;
     }
     if (minutes >= 60) {
         hours += minutes / 60;
         minutes = minutes % 60;
     }
     count++;
 }
 
 /**
  * @brief Конструктор копирования Time
  * @param other Объект для копирования
  */
 Time::Time(const Time& other) : hours(other.hours), minutes(other.minutes), seconds(other.seconds) {
     count++;
 }
 
 /**
  * @brief Деструктор Time
  */
 Time::~Time() {
     count--;
 }
 
 /**
  * @brief Получить количество активных объектов Time
  * @return Количество объектов
  */
 int Time::getCount() {
     return count;
 }
 
 /**
  * @brief Префиксный инкремент
  * @return Ссылка на измененный объект
  */
 Time& Time::operator++() {
     seconds++;
     if (seconds >= 60) {
         minutes++;
         seconds = 0;
     }
     if (minutes >= 60) {
         hours++;
         minutes = 0;
     }
     return *this;
 }
 
 /**
  * @brief Постфиксный инкремент
  * @return Копия объекта до изменения
  */
 Time Time::operator++(int) {
     Time temp = *this;
     seconds++;
     if (seconds >= 60) {
         minutes++;
         seconds = 0;
     }
     if (minutes >= 60) {
         hours++;
         minutes = 0;
     }
     return temp;
 }
 
 /**
  * @brief Префиксный декремент
  * @return Ссылка на измененный объект
  */
 Time& Time::operator--() {
     seconds--;
     if (seconds < 0) {
         minutes--;
         seconds = 59;
     }
     if (minutes < 0) {
         hours--;
         minutes = 59;
     }
     if (hours < 0) hours = 0;
     return *this;
 }
 
 /**
  * @brief Постфиксный декремент
  * @return Копия объекта до изменения
  */
 Time Time::operator--(int) {
     Time temp = *this;
     seconds--;
     if (seconds < 0) {
         minutes--;
         seconds = 59;
     }
     if (minutes < 0) {
         hours--;
         minutes = 59;
     }
     if (hours < 0) hours = 0;
     return temp;
 }
 
 /**
  * @brief Оператор сложения с присваиванием
  * @param other Время для добавления
  * @return Ссылка на измененный объект
  */
 Time& Time::operator+=(const Time& other) {
     hours += other.hours;
     minutes += other.minutes;
     seconds += other.seconds;

     if (seconds >= 60) {
         minutes += seconds / 60;
         seconds = seconds % 60;
     }
     if (minutes >= 60) {
         hours += minutes / 60;
         minutes = minutes % 60;
     }
     
     return *this;
 }
 
 /**
  * @brief Оператор вычитания с присваиванием
  * @param other Время для вычитания
  * @return Ссылка на измененный объект
  */
 Time& Time::operator-=(const Time& other) {
     hours -= other.hours;
     minutes -= other.minutes;
     seconds -= other.seconds;
     
     if (seconds < 0) {
         minutes--;
         seconds += 60;
     }
     if (minutes < 0) {
         hours--;
         minutes += 60;
     }
     if (hours < 0) {
         hours = minutes = seconds = 0;
     }
     
     return *this;
 }
 
 /**
  * @brief Оператор сложения времени
  * @param other Время для сложения
  * @return Новый объект Time с результатом
  */
 Time Time::operator+(const Time& other) const {
     Time result = *this;
     result += other;
     return result;
 }
 
 /**
  * @brief Оператор вычитания времени
  * @param other Время для вычитания
  * @return Новый объект Time с результатом
  */
 Time Time::operator-(const Time& other) const {
     Time result = *this;
     result -= other;
     return result;
 }
 
 /**
  * @brief Оператор "меньше"
  * @param other Время для сравнения
  * @return true если текущее время меньше other
  */
 bool Time::operator<(const Time& other) const {
     if (hours != other.hours) return hours < other.hours;
     if (minutes != other.minutes) return minutes < other.minutes;
     return seconds < other.seconds;
 }
 
 /**
  * @brief Оператор "больше"
  * @param other Время для сравнения
  * @return true если текущее время больше other
  */
 bool Time::operator>(const Time& other) const {
     return other < *this;
 }
 
 /**
  * @brief Оператор "меньше или равно"
  * @param other Время для сравнения
  * @return true если текущее время <= other
  */
 bool Time::operator<=(const Time& other) const {
     return !(*this > other);
 }
 
 /**
  * @brief Оператор "больше или равно"
  * @param other Время для сравнения
  * @return true если текущее время >= other
  */
 bool Time::operator>=(const Time& other) const {
     return !(*this < other);
 }
 
 /**
  * @brief Оператор равенства
  * @param other Время для сравнения
  * @return true если времена равны
  */
 bool Time::operator==(const Time& other) const {
     return hours == other.hours && minutes == other.minutes && seconds == other.seconds;
 }
 
 /**
  * @brief Оператор неравенства
  * @param other Время для сравнения
  * @return true если времена не равны
  */
 bool Time::operator!=(const Time& other) const {
     return !(*this == other);
 }
 
 /**
  * @brief Вывод времени в формате HH:MM:SS
  */
 void Time::show() const {
     cout << setw(2) << setfill('0') << hours << ":"
          << setw(2) << setfill('0') << minutes << ":"
          << setw(2) << setfill('0') << seconds;
 }
 
 /**
  * @brief Конструктор Event
  * @param eventName Название события
  * @param startTime Время начала
  * @param endTime Время окончания
  */
 Event::Event(string eventName, Time startTime, Time endTime)
     : name(eventName), start(startTime), end(endTime), duration(end - start) {
 }
 
 /**
  * @brief Вывод информации о событии
  */
 void Event::showInfo() const {
     cout << name << " [";
     start.show();
     cout << " - ";
     end.show();
     cout << "] Длит: ";
     duration.show();
     cout << endl;
 }
 
 /**
  * @brief Добавить событие в расписание
  * @param event Событие для добавления
  */
 void Schedule::addEvent(const Event& event) {
     events.push_back(event);
 }
 
 /**
  * @brief Показать все события расписания
  */
 void Schedule::showAll() const {
     if (events.empty()) {
         cout << "Расписание пусто" << endl;
         return;
     }
     
     cout << "Ваше расписание:" << endl;
     for (int i = 0; i < events.size(); i++) {
         cout << i + 1 << ". ";
         events[i].showInfo();
     }
 }
 
 /**
  * @brief Очистить расписание
  */
 void Schedule::clear() {
     events.clear();
 }
 
 /**
  * @brief Очистка буфера ввода
  */
 void clearInput() {
     cin.clear();
     cin.ignore(1000, '\n');
 }
 
 /**
  * @brief Ожидание нажатия Enter
  */
 void waitEnter() {
     cout << "Нажмите Enter...";
     clearInput();
     cin.get();
 }
 
 /**
  * @brief Отображение главного меню
  */
 void showMenu() {
     system("clear");
     cout << "РАСПИСАНИЕ НА ДЕНЬ" << endl;
     cout << "==================" << endl;
     cout << "1. Показать расписание" << endl;
     cout << "2. Добавить событие" << endl;
     cout << "3. Операции со временем" << endl;
     cout << "4. Очистить расписание" << endl;
     cout << "0. Выход" << endl;
     cout << "==================" << endl;
     cout << "Выбор: ";
 }
 
 /**
  * @brief Отображение меню операций со временем
  */
 void showTimeMenu() {
     system("clear");
     cout << "ОПЕРАЦИИ СО ВРЕМЕНЕМ" << endl;
     cout << "====================" << endl;
     cout << "1. Сравнить время начала" << endl;
     cout << "2. Сравнить время окончания" << endl;
     cout << "3. Сравнить длительности" << endl;
     cout << "4. Сложить длительности" << endl;
     cout << "5. Увеличить время (++)" << endl;
     cout << "6. Уменьшить время (--)" << endl;
     cout << "0. Назад" << endl;
     cout << "====================" << endl;
     cout << "Выбор: ";
 }
 
 /**
  * @brief Меню операций со временем
  * @param schedule Расписание для работы
  */
 void timeOperations(Schedule& schedule) {
     int choice;
     
     do {
         showTimeMenu();
         cin >> choice;
         
         if (cin.fail()) {
             clearInput();
             cout << "Ошибка!" << endl;
             waitEnter();
             continue;
         }
         
         // Проверка достаточного количества событий
         if (schedule.getCount() < 2 && choice >= 1 && choice <= 4) {
             cout << "Нужно 2 события!" << endl;
             waitEnter();
             continue;
         }
         
         if (schedule.getCount() < 1 && (choice == 5 || choice == 6)) {
             cout << "Нужно 1 событие!" << endl;
             waitEnter();
             continue;
         }
         
         switch (choice) {
             case 1: {
                 // Сравнение времени начала 
                 schedule.showAll();
                 int i1, i2;
                 cout << "Первое событие: ";
                 cin >> i1;
                 cout << "Второе событие: ";
                 cin >> i2;
                 
                 Time t1 = schedule.getEvent(i1-1).getStart();
                 Time t2 = schedule.getEvent(i2-1).getStart();
                 
                 cout << "Сравнение:" << endl;
                 t1.show(); cout << " < "; t2.show(); cout << ": " << (t1 < t2 ? "ДА" : "НЕТ") << endl;
                 t1.show(); cout << " > "; t2.show(); cout << ": " << (t1 > t2 ? "ДА" : "НЕТ") << endl;
                 t1.show(); cout << " == "; t2.show(); cout << ": " << (t1 == t2 ? "ДА" : "НЕТ") << endl;
                 waitEnter();
                 break;
             }
             case 2: {
                 // Сравнение времени окончания 
                 schedule.showAll();
                 int i1, i2;
                 cout << "Первое событие: ";
                 cin >> i1;
                 cout << "Второе событие: ";
                 cin >> i2;
                 
                 Time t1 = schedule.getEvent(i1-1).getEnd();
                 Time t2 = schedule.getEvent(i2-1).getEnd();
                 
                 cout << "Сравнение:" << endl;
                 t1.show(); cout << " < "; t2.show(); cout << ": " << (t1 < t2 ? "ДА" : "НЕТ") << endl;
                 t1.show(); cout << " > "; t2.show(); cout << ": " << (t1 > t2 ? "ДА" : "НЕТ") << endl;
                 waitEnter();
                 break;
             }
             case 3: {
                 // Сравнение длительностей 
                 schedule.showAll();
                 int i1, i2;
                 cout << "Первое событие: ";
                 cin >> i1;
                 cout << "Второе событие: ";
                 cin >> i2;
                 
                 Time t1 = schedule.getEvent(i1-1).getDuration();
                 Time t2 = schedule.getEvent(i2-1).getDuration();
                 
                 cout << "Сравнение:" << endl;
                 t1.show(); cout << " < "; t2.show(); cout << ": " << (t1 < t2 ? "ДА" : "НЕТ") << endl;
                 t1.show(); cout << " == "; t2.show(); cout << ": " << (t1 == t2 ? "ДА" : "НЕТ") << endl;
                 waitEnter();
                 break;
             }
             case 4: {
                 // Сложение длительностей
                 schedule.showAll();
                 int i1, i2;
                 cout << "Первое событие: ";
                 cin >> i1;
                 cout << "Второе событие: ";
                 cin >> i2;
                 
                 Time t1 = schedule.getEvent(i1-1).getDuration();
                 Time t2 = schedule.getEvent(i2-1).getDuration();
                 Time sum = t1 + t2;
                 
                 cout << "Сумма: ";
                 t1.show(); cout << " + "; t2.show(); cout << " = "; sum.show(); cout << endl;
                 waitEnter();
                 break;
             }
             case 5: {
                 // инкремент
                 schedule.showAll();
                 int i;
                 cout << "Выберите событие: ";
                 cin >> i;
                 
                 Time t = schedule.getEvent(i-1).getStart();
                 cout << "Исходное: "; t.show(); cout << endl;
                 cout << "++время: "; (++t).show(); cout << endl;
                 cout << "время++: "; (t++).show(); cout << " (стало: "; t.show(); cout << ")" << endl;
                 waitEnter();
                 break;
             }
             case 6: {
                 // декремент
                 schedule.showAll();
                 int i;
                 cout << "Выберите событие: ";
                 cin >> i;
                 
                 Time t = schedule.getEvent(i-1).getEnd();
                 cout << "Исходное: "; t.show(); cout << endl;
                 cout << "--время: "; (--t).show(); cout << endl;
                 cout << "время--: "; (t--).show(); cout << " (стало: "; t.show(); cout << ")" << endl;
                 waitEnter();
                 break;
             }
             case 0:
                 return;
             default:
                 cout << "Неверный выбор!" << endl;
                 waitEnter();
                 break;
         }
     } while (choice != 0);
 }
 
 /**
  * @brief Главная функция программы
  * @return Код завершения программы
  * 
  * Создает объект расписания и управляет пользовательским интерфейсом
  */

 int main() {
     Schedule schedule;
     int choice;
     
     do {
         showMenu();
         cin >> choice;
         
         if (cin.fail()) {
             clearInput();
             cout << "Ошибка ввода!" << endl;
             waitEnter();
             continue;
         }
         
         switch (choice) {
             case 1:
                 schedule.showAll();
                 waitEnter();
                 break;
             case 2: {
                 // Добавление нового события
                 string name;
                 int h1, m1, s1, h2, m2, s2;
                 
                 clearInput();
                 cout << "Название: ";
                 getline(cin, name);
                 cout << "Начало (ч м с): ";
                 cin >> h1 >> m1 >> s1;
                 cout << "Конец (ч м с): ";
                 cin >> h2 >> m2 >> s2;
                 
                 Event newEvent(name, Time(h1, m1, s1), Time(h2, m2, s2));
                 schedule.addEvent(newEvent);
                 cout << "Событие добавлено!" << endl;
                 waitEnter();
                 break;
             }
             case 3:
                 timeOperations(schedule);
                 break;
             case 4:
                 schedule.clear();
                 cout << "Расписание очищено!" << endl;
                 waitEnter();
                 break;

             case 0:
                 cout << "Выход..." << endl;
                 break;
             default:
                 cout << "Неверный выбор!" << endl;
                 waitEnter();
                 break;
         }
     } while (choice != 0);
     

     return 0;
 }