#include <iostream>
#include <deque>

int main()
{
    int n, k;
    n = 5;
    k = 3;

    std::cin >> n >> k;

    // создать список номеров солдат
    std::deque<int> solders(n);
    for (size_t i = 0; i < solders.size(); i++)
    {
        solders[i] = i + 1;
    }


    // кажый раунд выкидывать k-того солдата после текущего
    // в конце раунда вывести номер выбывшего солдата. его номер сделать текущим
    // на первом раунде начинаем с 1го солдата
    int current{ 0 };
    while (solders.size())
    {
        //найти позицию удаляемого солдата{
        if (current + k - 1 < solders.size())
        {
            current += k - 1;
        }
        else if (solders.size() == 1)
        {
            current = 0;
        }
        else if(current == solders.size() && k-1 == solders.size())
        {
            current = 0;
        }
        else if (solders.size()==2)
        {
            current = !(current%2) ^ !((k-1)%2);
        }
        else
        {
            if (k > solders.size())
            {
                current = (current + k - 1) % solders.size();
            }
            else
            {
                current = (current + k - 1) - solders.size();
            }
            if (solders.size() == current)
            {
                current--;
            }
        }
        //
        std::cout << solders[current] << ' ';
        solders.erase(solders.begin() + current);
    }


   
}