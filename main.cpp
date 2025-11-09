 #include <iostream>
 #include <memory>

 class Box{

    public:
    int value=0;

    public:
    Box(){}
    Box(int x):value(x){}


};


int main() {

setlocale(LC_ALL, "ru");

//массив
std::unique_ptr<Box[]> p1=std::make_unique<Box[]>(5);

//Заполняю массив объектами
const size_t size=5;
std::cout<<"Введите числа: "<<std::endl;
for(size_t i=0; i<size; i++){
    std::cin>>p1[i].value;
   
}

//Вывод в консоль элементы массива
std::cout<<"Вывод в консоль элементы массива: ";
for(size_t i=0; i<size; i++){
    std::cout<<p1[i].value<<" ";
}
std::cout<<std::endl;

//лямбда функция f1 принимающая число(по значению) и возводящую переданное число в квадрат 
auto f1=[](int x){return x*x;};

//новая лямбда функция f2 (без передачи владения): 
//1.принимающую массив, его размер и лямбду функцию
//2.применяющую в цикле лямбда функцию возведения в квадрат к каждому элементу массива
auto f2=[](Box* box, size_t sizet, auto lamd){
    for(size_t i=0; i<sizet; i++) {
    box[i].value=lamd(box[i].value);
}};

//передаю параметры в функцию f2
f2(p1.get(), size, f1);

//Вывод на консоль, возведенные в квадрат каждый элемент массива
std::cout<<"Вывод в консоль: элементы массива, возведённые в квадрат: ";
for(size_t i=0; i<size; i++){
    std::cout<<p1[i].value<<" ";
}
std::cout<<std::endl;

//Лямбда функция (с передачей владения)
std::unique_ptr<Box[]> p=std::move(p1);
std::cout<<"Вывод в консоль f3 с передачей владения: ";
auto f3=[](Box* p, size_t s){
    for(size_t i=0; i<s; i++){
     std::cout<<p[i].value<<" ";
    }

    
};
f3(p.get(), size);
std::cout<<std::endl;


if(!p1) {
    std::cout<<"p1=nullptr" <<std::endl;
}
return 0;
 }































// // class Derived;  // Предварительное объявление для shared_ptr<Derived> в Base

// // class Base {
// // public:
// //     std::shared_ptr<Derived> derived_ptr;  // Поле для указателя на Derived
// //     virtual ~Base() { std::cout << "Destructor Base" << std::endl; }
// //     virtual void say() { std::cout << "vizvan say" << std::endl; }
// // };

// // class Derived : public Base {
// // public:
// //     std::weak_ptr<Base> base_ptr;  // Поле для указателя на Base
// //     ~Derived() override { std::cout << "Destructor Derived" << std::endl; }  // Добавил вывод для демонстрации
// //     void say() override { std::cout << "Govory" << std::endl; }
// // };

// // int main() {
// //     std::shared_ptr<Base> parent = std::make_shared<Base>();  // Указатель на Base
// //     std::shared_ptr<Derived> child = std::make_shared<Derived>();  // Указатель на Derived

// //     std::cout << "До присваиваний:" << std::endl;
// //     std::cout << "use_count для Base: " << parent.use_count() << std::endl;  // 1
// //     std::cout << "use_count для Derived: " << child.use_count() << std::endl;  // 1

// //     // Обращение к derived_ptr объекта базового класса и присваивание объекта child
// //     parent->derived_ptr = child;

// //     // Обращение к base_ptr объекта дочернего класса и присваивание объекта parent
// //     child->base_ptr = parent;

// //     std::cout << "\nПосле присваиваний:" << std::endl;
// //     std::cout << "use_count для Base: " << parent.use_count() << std::endl;  // 2
// //     std::cout << "use_count для Derived: " << child.use_count() << std::endl;  // 2

// //     // Опционально: демонстрация вызовов (не требуется задачей, но для проверки)
// //     parent->say();  // Выведет "vizvan say"
// //     child->say();   // Выведет "Govory"

// //     // Ручной сброс для разрушения цикла и вызова деструкторов
// //     parent->derived_ptr.reset();  // Сбрасываем derived_ptr
// //     child->base_ptr.reset();      // Сбрасываем base_ptr

// //     std::cout << "\nПосле сброса (объекты уничтожены):" << std::endl;
// //     std::cout << "use_count для Base: " << parent.use_count() << std::endl;  // 1 (только parent)
// //     std::cout << "use_count для Derived: " << child.use_count() << std::endl;  // 1 (только child)

// //     return 0;  // Теперь деструкторы вызовутся: Destructor Derived, Destructor Base
// // }


// #include<iostream>
// #include<memory>

// class Derived;
// class Base{
// public:
// std::shared_ptr<Derived> derived_ptr;
// virtual ~Base(){std::cout<<"Destructor Base"<<std::endl;}
// void virtual say() { std::cout << "vizvan say" << std::endl; }
// };

// class Derived:public Base {
// public:
// std::shared_ptr<Base> base_ptr; 
// ~Derived() override{}
// void say() override {
//     std::cout<<"Govory"<<std::endl;}
  
// };


// int main() {
// std::shared_ptr<Base> parent=std::make_shared<Base>();
// std::shared_ptr<Base> parent=std::make_shared<Derived>();


//     // std::unique_ptr<Base> u_ptr1=std::make_unique<Derived>();
//     // u_ptr1->say();

//     // std::unique_ptr<Base> u_ptr2;
//     // u_ptr2=std::move(u_ptr1);
//     // if(nullptr==u_ptr1){ std::cout<<"u_ptr==nullptr"; }

 


// }
