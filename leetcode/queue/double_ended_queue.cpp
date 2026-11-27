#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>
#define endl "\n"
#define DEQUEUE_EMPTY std::runtime_error("Dequeue is Empty!")

template <typename T>
class Dequeue{
    private:
        std::vector<T> v;
        int head{0};
        int tail{-1};
        int mid{-1};

        void resize(){
            std::vector<T> tmp(v.empty() ? 4 : v.size() * 3);
            mid = (tmp.size() - this->size()) / 2;
            for (int i = 0; i < this->size() && !isEmpty(); ++i)
                tmp[mid + i] = std::move(v[head + i]);
            tail = mid + this->size() - 1;
            head = mid;
            v = std::move(tmp);
        }
    public:
        Dequeue(){}
        Dequeue(T val): head(0), tail(0){v.emplace_back(std::move(val));}
        ~Dequeue(){v.erase(v.begin(), v.end());}

        void pushFront(T val){
            if(v.empty() || head == 0) this->resize();
            v[--head] = std::move(val);
        }
        void pushBack(T val){
            if(v.empty() || tail == (v.size() - 1)) this->resize();
            v[++tail] = std::move(val);
        }
        void popFront(){
            if(isEmpty()) throw DEQUEUE_EMPTY;
            else ++head;
            if(isEmpty()) { head = 0; tail = -1; }
        }
        void popBack(){
            if(isEmpty()) throw DEQUEUE_EMPTY;
            else --tail;
            if(isEmpty()) { head = 0; tail = -1; }
        }
        T peekFront(){return (isEmpty())?throw DEQUEUE_EMPTY: this->v[head];}
        T peekBack(){return (isEmpty())?throw DEQUEUE_EMPTY: this->v[tail];}
        bool isEmpty(){return tail<head;}
        size_t size(){return (isEmpty())?0:tail-head+1;}

       };

int main (int argc, char *argv[]) {
    std::cout<<endl<<"----Numbers----"<<endl;
    Dequeue<int> num(567);
    num.pushBack(234);
    num.pushBack(345);
    num.pushFront(67);
    num.pushFront(89);
    num.pushFront(90);
    num.popBack();
    std::cout<<num.peekFront()<<endl;
    std::cout<<num.peekBack()<<endl;

    std::cout<<endl<<"----std::string----"<<endl;
    Dequeue<std::string> d("something");
    d.pushBack("code");
    d.pushBack("asdf");
    d.pushFront("data");
    d.pushFront("fuck");
    std::cout<<d.peekFront()<<endl;
    std::cout<<d.peekBack()<<endl;
    d.popBack();

    std::cout<<endl<<"----const char*----"<<endl;
    Dequeue<const char*> c("something");
    c.pushBack("code");
    c.pushBack("asdf");
    c.pushFront("data");
    c.pushFront("fuck");
    c.popBack();
    std::cout<<c.peekFront()<<endl;
    std::cout<<c.peekBack()<<endl;
    d.popBack();

    return EXIT_SUCCESS;
}
