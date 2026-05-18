#include <iostream>

#include <vector>
#include <array>

// сегоднящние библиотеки
#include <list>
#include <deque>

//======
#include <set>
#include <map>

//============
#include <unordered_set>
#include <unordered_map>

#include <type_traits>//мощная библиоткека определения свойств типов данных

// утилиты для упрощения задачи
#include <chrono>
#include <algorithm>
#include <random>

//при работе со встроенными массивами мы всегда работаем с 
// неэкранированными данными. так как массивы передаются 
// всегда по адресу(указателю) и никогда не копируются
void Print(int arr[10])
{
    for (int i = 0; i < 10; i++) {
        std::cout << arr[i] << ' ';
    }
    std::cout << '\n';
}
// изменения переданного массива отразятся на всей программе
void Chenge(int arr[10])
{
    for (int i = 10-1; i >=0; i--) {
        arr[i] = i;
    }
}
// так же мы не защищенны от подмены размерности массива передающим
// пользователем

//=====================================
// Объектные массивы из stl  умеют контралировать размер
// при попытке передать массив неправильной длинны - ошибка компиляции
void Print(std::array<int, 10>  arr)
{
    for (int i = 0; i < arr.size(); i++) {
        std::cout << arr[i] << ' ';
    }
    std::cout << '\n';
}

void Chenge(std::array<int, 10>  arr)
{
    for (auto& i : arr)
    {
        i = 99;
    }
}

int Example1()
{
    std::array<int,10> arr1{1,2,3,4,5};
    int arr2[10]{ 1,2,3,4,5,6,7,8,9,10 };
    //в случае локального использования разница между встроенным и 
    //объектным статическим массивом не большая

    // при взаимодействии с данными массивами в разных частях программы
    // возникают разные паттерны работы
    Print(arr2);
    Chenge(arr2);
    Print(arr2);

    for (auto& al : arr2) {
        std::cout << al << ' ';
    }
    std::cout << "\n";

    Print(arr1);
    Chenge(arr1);
    Print(arr1);

    //Методы статического массива содержат полный набор 
    // для доступа к элементам и обработке и доступа но 
    // полностью отсутствуют методы изменяющие состав коллекции

    std::vector<int> d_arr1;// для работы с памятью такое создание
                            // аналогично выделению new int[0]
    int* d_arr2 = new int[0] {};
    delete[] d_arr2;
    // при сравнении работы динамических массивов "ручных" и объектных
    // вылезает необходимость полного контроля над хранением данных 
    // со стороны пользователя при ручной работе.
    // экономьте время и используйте сразу готовый вариант так как
    // проблемы с передачей "сырых" массивов по указателю и контроля 
    // размера никуда не деваются и у динамической версии

    std::vector<int> d_arr3(10);
    //при создании вектора с указанием размера это std::array<int,10>
    // но не полностью в vector выделяется динамическая память
    // но в обоих случаях создаются 10 объектов с помощью 
    // конструктора типа

    // если нужно создать массив и выделить память без создания объектов
    d_arr1.reserve(10);
    // метод выделит память и увеличит capacity значение вектора
/*    struct User {
        //
        //
        //
        //
        //
    };// миллион структур надо записать в вектор
    /// записываем 10 до лимита вместимости
    ///     ищем место под 15 элементов
    ///     переносим данные из 10 в 15
    /// записываем 15 до лимита вместимости
    ///     ищем место под 23 элемента
    ///     переносим из 15 в 23 
    ///*/

    d_arr1.resize(5);
    // изменяет размер size коллекции до указанного
    // если размер больше чем старый то пустые элементы заполняются 
    // с помощью констркторов по умолчанию
    // если меньше то элементы с конца удаляются с помощью деструкторов
    // память выделяется только в случае если её не хватило в плюс
    // в минус вместимость не изменяется

    //push, emplase, insert
    d_arr1.push_back(1);
    // требуют строго образец того типа данных который хранится
    d_arr1.emplace_back(4);
    //дребует набор данных для конструктора типа 
    // не обязателен готовый объект

    d_arr1.insert(d_arr1.begin(), { 3 });
    // принимает итератор и образец объекта который нужно разместить 
    // на указанную с помощью итератора позицию

    d_arr1.emplace(d_arr1.begin(), 3);
    // принимает итератор и данные для конструктора объекта который нужно разместить 
    // на указанную с помощью итератора позицию


    auto it = d_arr1.begin();
    //мы получили итератор на массив
    // std::vector<int>::iterator - общий вид по факту у них есть различия

/// Итераторы типы:
///     линейные
///     адресные
///     направленные
///     константные
/// 
///     возвратные
///
   
    std::vector<int> demo_it{ 1,2,3,4,5,56,6,78,9 };

    for (auto it = demo_it.begin(); it != demo_it.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';
    // так как итератор вектора линейный то мы можем использовать 
    // и числовую арифметику а не толькор инткримент
    /*for (auto it = demo_it.begin(); it < demo_it.end(); it+=2) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';*/

    for (auto it = demo_it.begin(); it != demo_it.end(); ++it) {
        *it = int(it._Ptr) % 10;
    }
    std::cout << '\n';
    for (auto it = demo_it.begin(); it != demo_it.end(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';

    for (auto it = demo_it.rbegin(); it != demo_it.rend(); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << '\n';

    auto c_it = demo_it.cbegin();
    //константный итератор не позволяет изменять элементы через себя 
    // и так же не позволяет изменять коллекцию из которой взят


    return 0;

}

int Example2() {
    using namespace std::chrono;

    const int iteration{ 10'000'000 };
    std::vector<int> first;
    std::list<int>   second;
    std::deque<int>  third;
    // добавление последовательное новых элементов
    // поиск элементов по значению
    // удаление элементов с произвольного места в коллекции
    auto time_begin = std::chrono::system_clock().now();
    for (size_t i = 0; i < iteration; i++)
    {
        first.push_back(i);
    }    
    auto time_end = system_clock().now();
    auto delta_vec = time_end - time_begin;
    time_begin = system_clock().now();
    for (size_t i = 0; i < iteration; i++)
    {
        second.push_back(i);
    }
    time_end = std::chrono::system_clock().now();
    auto delta_list = time_end - time_begin;
    time_begin = std::chrono::system_clock().now();
    for (size_t i = 0; i < iteration; i++)
    {
        third.push_back(i);
    }
    time_end = std::chrono::system_clock().now();
    auto delta_deq = time_end - time_begin;
    //=================================================
    auto vec_time = duration_cast<milliseconds>(delta_vec).count();
    auto list_time = duration_cast<milliseconds>(delta_list).count();
    auto deq_time = duration_cast<milliseconds>(delta_deq).count();

    std::cout << "vector fullfilled: " << vec_time << "ms.\n";
    std::cout << "list fullfilled: " << list_time << "ms.\n";
    std::cout << "deque fullfilled: " << deq_time << "ms.\n";

    //===========================
    //scrumble vector

    std::shuffle(first.begin(), first.end(), std::random_device());
    //(first.size()>10)?10:first.size()
    for (size_t i = 0; i < 10; i++)
    {
        std::cout << first[i] << ' ';
    }
    std::cout << '\n';
    //===========================

    int sample = first[25];

    time_begin = std::chrono::system_clock().now();
    auto place = std::find(second.begin(),second.end(),sample);
    time_end = std::chrono::system_clock().now();
    if (place != second.end()) {
        std::cout << "we find element in list\n";
    }    
    delta_list = time_end - time_begin;

    time_begin = std::chrono::system_clock().now();
    auto place_dq = std::find(third.begin(), third.end(), sample);
    time_end = std::chrono::system_clock().now();
    if (place_dq != third.end()) {
        std::cout << "we find element in deque\n";
    }
    delta_list = time_end - time_begin;

    //for wector - new sample
    sample = *(++place_dq);

    time_begin = std::chrono::system_clock().now();
    auto place_vec = std::find(first.begin(), first.end(), sample);
    time_end = std::chrono::system_clock().now();
    if (place_vec != first.end()) {
        std::cout << "we find element in vector\n";
    }
    delta_list = time_end - time_begin;

    //=================================================
    vec_time = duration_cast<milliseconds>(delta_vec).count();
    list_time = duration_cast<milliseconds>(delta_list).count();
    deq_time = duration_cast<milliseconds>(delta_deq).count();

    std::cout << "vector searced: " << vec_time << "ms.\n";
    std::cout << "list searced: " << list_time << "ms.\n";
    std::cout << "deque searced: " << deq_time << "ms.\n";

    //===========================

    time_begin = std::chrono::system_clock().now();
    for (auto it = second.begin(); it != second.end(); it++) {
        sample = *it;
    }
    time_end = std::chrono::system_clock().now();
    delta_list = time_end - time_begin;
    list_time = duration_cast<milliseconds>(delta_list).count();
    std::cout << "full stepping: postfix. " << list_time << '\n';

    time_begin = std::chrono::system_clock().now();
    for (auto it = second.begin(); it != second.end(); ++it) {
        sample = *it;
    }
    time_end = std::chrono::system_clock().now();
    delta_list = time_end - time_begin;
    list_time = duration_cast<milliseconds>(delta_list).count();
    std::cout << "full stepping: prefix. " << list_time << '\n';

    ///===============================

    auto it_clear_vect = first.begin() + 10;
    auto it_clear_deq = third.begin() + 10;
    auto it_clear_lst = second.begin();
    for (size_t i = 0; i < 10; i++)
    {
        ++it_clear_lst;
    }

    time_begin = std::chrono::system_clock().now();
/*    for (size_t i = 0; i < 10; i++)
    {*/
        first.erase(it_clear_vect,it_clear_vect+10);
/*        //после очистки элемента итератор потеряет целостность
        //надо починить
        --it_clear_vect;
        ++it_clear_vect;*/
  //  }
    time_end = std::chrono::system_clock().now();
    delta_vec = time_end - time_begin;
    vec_time = duration_cast<milliseconds>(delta_vec).count();

    time_begin = std::chrono::system_clock().now();

    auto it_clear_lst_END = it_clear_lst;
    for (size_t i = 0; i < 10; i++)
    {
        ++it_clear_lst_END;
    }

        second.erase(it_clear_lst, it_clear_lst_END);


    time_end = std::chrono::system_clock().now();
    delta_list = time_end - time_begin;
    list_time = duration_cast<milliseconds>(delta_list).count();

    time_begin = std::chrono::system_clock().now();

        third.erase(it_clear_deq, it_clear_deq+10);

    time_end = std::chrono::system_clock().now();
    delta_deq = time_end - time_begin;
    deq_time = duration_cast<milliseconds>(delta_deq).count();

    std::cout << "Vector block erased: " << vec_time << " ms\n";
    std::cout << "List block erased: " << list_time << " ms\n";
    std::cout << "Deque block erased: " << deq_time << " ms\n";

    return 0;
}

int Example3() {
    const int length = 10'100'000;
    std::vector<int> base_coll;
    base_coll.reserve(length);

    std::random_device rd;
    std::uniform_int_distribution<int> distr(100'000, 999'999);

    for (size_t i = 0; i < base_coll.capacity(); i++)
    {
        base_coll.push_back(distr(rd));
    }

    std::vector<int> first_vec;

    auto time_start = std::chrono::system_clock::now();
    for (auto& el : base_coll) {
        first_vec.push_back(el);
    }
    auto time_end = std::chrono::system_clock::now();
    auto delta_vec = time_end - time_start;

    std::set<int> first_set;
    time_start = std::chrono::system_clock::now();
    for (auto& el : base_coll) {
        //в отличии от простых коллекций мы помещаем элементы 
        //просто с помощью вставки
        first_set.insert(el);
    }
    time_end = std::chrono::system_clock::now();
    auto delta_set = time_end - time_start;

    using namespace std::chrono;

    auto vec_time = duration_cast<milliseconds>(delta_vec).count();
    auto set_time = duration_cast<milliseconds>(delta_set).count();


    std::cout << "Vector filled: " << vec_time << " ms\n";
    std::cout << "Set filled: " << set_time << " ms\n";

    int searсhed = base_coll.back();


    //ищем элементы
    time_start = std::chrono::system_clock::now();
    bool flag_vec{};
    auto place = std::find(first_vec.begin(), first_vec.end(), searсhed);
    time_end = std::chrono::system_clock::now();
    delta_vec = time_end - time_start;
    if (place != first_vec.end()) {
        flag_vec = true;
    }
    time_start = std::chrono::system_clock::now();
    bool flag_set = first_set.contains(searсhed);
    time_end = std::chrono::system_clock::now();
    delta_set = time_end - time_start;

    vec_time = duration_cast<nanoseconds>(delta_vec).count();
    set_time = duration_cast<nanoseconds>(delta_set).count();


    std::cout << "Vector " << (flag_vec?"find":"end") << 
        ": " << vec_time << " ns\n";
    std::cout << "Set " << (flag_vec ? "find" : "end") << 
        ": " << set_time << " ns\n";

    //====================================================
    // при работе с map скорости и правила взамодействия такие же
    // как и у set

    // заполнение map через ключи и значения
    //        | -------------- тип ключа
    //        V     v--------- тип значения
    std::map<int, int> first_map;

    for (size_t i = 0; i < base_coll.size(); i++)
    {
        // указание нового индекса автоматически 
        // позволит создать новое значение и 
        // заполнить его
        first_map[i] = base_coll[i];
        //first_map.insert({ i,base_coll[i] });
        // более правильным считается вариант 
        // с методом insert так как он может сообщить 
        // об ошибках
    }

    for (auto& i : first_map)
    { }
    for (auto it = first_map.begin(); it != first_map.end();++it)
    { }
    // САМОЕ ПЛОХОЕ ЧТО МОЖНО СДЕЛАТЬ С SET И MAP КОЛЛЕКЦИЯМИ


    return 0;
}

class Number
{
public:
    //без конструктора и деструктора по умолчанию std::array нас не примет
    Number() = default;
    ~Number() = default;

    Number(int num):num_(num){}


    // для вектора становится кретично иметь в доступе конструктор и присваивание копированием
    /*Number(const Number &) = delete;
    Number &operator=(const Number &) = delete;*/

    void SetNum(int num) { num_ = num; }

    int GetNum() const { return num_; }

    bool operator<(const Number &rso)const { return num_<rso.num_; }

    //unsigned int hash() { return 0; }

    friend bool operator==(const Number &lso, const Number &rso) { return lso.num_ == rso.num_; }

private:
    int num_;
};

//для коллекций "простых"(array, vector, deque, list)
// нам нужно конструкитор по умолчанию, деструктор, конструктор и оператор копирования

// для set требуется выполнять всё для "простых" и иметь поератор <

// так как map хранит пару key+value то для key дей ствуют правила set элементов
// а для value правила "простых" коллекций

namespace std
{
    template<>
    struct hash<Number>
    {
        size_t operator()(const Number &obj)const
        {
            return hash<int>()(obj.GetNum());
        }
    };
}


int main()
{
    std::array<Number, 3> arr1{ Number(3),Number(6),Number(9) };
    //for (size_t i = 0; i < arr1.size(); i++)
    //{
    //    arr1[i] = i + 1;
    //}
    for (auto &i : arr1)
    {
        std::cout << i.GetNum() << '\n';
    }

    // так как вектор живёт в куче то ему нужно скопировать данные
    std::vector<Number> arr2{ Number(3),Number(6),Number(9) };
    for (auto &i : arr2)
    {
        std::cout << i.GetNum() << '\n';
    }

    std::set<Number> arr3;
    arr3.insert(Number(10));
    arr3.insert(Number(5));
    arr3.insert(Number(1));

    for (auto &i : arr3)
    {
        std::cout << i.GetNum() << '\n';
    }

    std::unordered_set<Number> arr4;
    arr4.insert(81);
    arr4.insert(90);
    arr4.insert(2);


    for (auto &i : arr4)
    {
        std::cout << i.GetNum() << '\n';
    }
    return 0;
}