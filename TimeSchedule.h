/**
 * @file TimeSchedule.h
 * @brief Заголовочный файл для классов Time, Event и Schedule
 * @author Ваше Имя
 * @date 2024
 */

 #ifndef TIMESCHEDULE_H
 #define TIMESCHEDULE_H
 
 #include <iostream>
 #include <string>
 #include <vector>
 
 /**
  * @class Time
  * @brief Класс для работы со временем (часы, минуты, секунды)
  * 
  * Класс предоставляет функциональность для хранения и операций со временем,
  * включая арифметические операции и сравнения.
  */
 class Time {
 private:
     int hours;      ///< Часы (0-23)
     int minutes;    ///< Минуты (0-59)
     int seconds;    ///< Секунды (0-59)
     
     static int count; ///< Счетчик созданных объектов Time
 
 public:
     /**
      * @brief Конструктор по умолчанию
      * 
      * Создает объект Time с нулевым временем (00:00:00)
      */
     Time();
     
     /**
      * @brief Параметрический конструктор
      * @param h Часы
      * @param m Минуты
      * @param s Секунды
      * 
      * Автоматически нормализует время (переносит переполнения)
      */
     Time(int h, int m, int s);
     
     /**
      * @brief Конструктор копирования
      * @param other Объект для копирования
      */
     Time(const Time& other);
     
     /**
      * @brief Деструктор
      */
     ~Time();
     
     // Геттеры
     int getHours() const { return hours; }   ///< Возвращает часы
     int getMinutes() const { return minutes; } ///< Возвращает минуты
     int getSeconds() const { return seconds; } ///< Возвращает секунды
     
     /**
      * @brief Получить количество созданных объектов Time
      * @return Количество активных объектов Time
      */
     static int getCount();
     
     // Операторы инкремента/декремента
     Time& operator++();    ///< Префиксный инкремент
     Time operator++(int);  ///< Постфиксный инкремент
     Time& operator--();    ///< Префиксный декремент
     Time operator--(int);  ///< Постфиксный декремент
     
     // Составные операторы присваивания
     Time& operator+=(const Time& other); ///< Сложение с присваиванием
     Time& operator-=(const Time& other); ///< Вычитание с присваиванием
     
     // Бинарные арифметические операторы
     Time operator+(const Time& other) const; ///< Сложение времени
     Time operator-(const Time& other) const; ///< Вычитание времени
     
     // Операторы сравнения
     bool operator<(const Time& other) const;  ///< Меньше
     bool operator>(const Time& other) const;  ///< Больше
     bool operator<=(const Time& other) const; ///< Меньше или равно
     bool operator>=(const Time& other) const; ///< Больше или равно
     bool operator==(const Time& other) const; ///< Равно
     bool operator!=(const Time& other) const; ///< Не равно
     
     /**
      * @brief Вывод времени в формате HH:MM:SS
      */
     void show() const;
 };
 
 /**
  * @class Event
  * @brief Класс для представления события с временными интервалами
  * 
  * Содержит название события, время начала, окончания и длительность.
  */
 class Event {
 private:
     std::string name; ///< Название события
     Time start;       ///< Время начала события
     Time end;         ///< Время окончания события
     Time duration;    ///< Длительность события (вычисляется автоматически)
 
 public:
     /**
      * @brief Конструктор события
      * @param eventName Название события
      * @param startTime Время начала
      * @param endTime Время окончания
      * 
      * Длительность вычисляется как разность между окончанием и началом
      */
     Event(std::string eventName, Time startTime, Time endTime);
     
     /**
      * @brief Вывод информации о событии
      */
     void showInfo() const;
     
     // Геттеры
     std::string getName() const { return name; } ///< Получить название
     Time getStart() const { return start; }      ///< Получить время начала
     Time getEnd() const { return end; }          ///< Получить время окончания
     Time getDuration() const { return duration; } ///< Получить длительность
 };
 
 /**
  * @class Schedule
  * @brief Класс для управления расписанием событий
  * 
  * Предоставляет функциональность для добавления, отображения 
  * и управления событиями в расписании.
  */
 class Schedule {
 private:
     std::vector<Event> events; ///< Вектор событий расписания
 
 public:
     /**
      * @brief Добавить событие в расписание
      * @param event Событие для добавления
      */
     void addEvent(const Event& event);
     
     /**
      * @brief Показать все события расписания
      */
     void showAll() const;
     
     /**
      * @brief Очистить расписание
      */
     void clear();
     
     /**
      * @brief Получить количество событий в расписании
      * @return Количество событий
      */
     int getCount() const { return events.size(); }
     
     /**
      * @brief Получить событие по индексу
      * @param index Индекс события
      * @return Ссылка на событие
      */
     Event& getEvent(int index) { return events[index]; }
 };
 
 #endif