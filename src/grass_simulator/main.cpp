#include <iostream>
#include <queue>
#include <utility>
#include <map>
#include <string>
#include <fstream>
#include <limits>

void day1();

int main()
{
    try
    {
        day1();
    }
    catch(...)
    {
        return 1;
    }
    return 0;
}


void day1()
{
    std::fstream fs("day1.txt");

    if(!fs.is_open())
    {
        std::cerr << "Error: unable to open file" << std::endl;
        throw;
    }
    // Key: Num, Val: Count
    std::map<int, int> dat{};
    
    std::string line{};
    while(std::getline(fs, line))
    {
        int num{};
        num = stoi(line);
        if(dat.find(num) == dat.end())
            dat[num] = 1;
        else ++dat[num];
    }
    fs.close();
    
    // Num, Num, Num, Count, Count, Count
    int s3[6]{};
    int l3[6]{};
    std::fill(s3 + 3, s3 + 6, INT_MAX);
    for(auto d : dat)
    {
        int smallest_L_Pt{};
        for(int i{1}; i < 3; ++i)
        {
            if(l3[i + 3] < l3[smallest_L_Pt + 3])
            smallest_L_Pt = i;
        }
        if(d.second > l3[smallest_L_Pt + 3])
        {
            l3[smallest_L_Pt] = d.first;
            l3[smallest_L_Pt + 3] = d.second;
        }

        int largest_S_Pt{};
        for(int i{1}; i < 3; ++i)
        {
            if(s3[i + 3] > s3[largest_S_Pt + 3])
                largest_S_Pt = i;
        }
        if(d.second < s3[largest_S_Pt + 3])
        {
            s3[largest_S_Pt] = d.first;
            s3[largest_S_Pt + 3] = d.second;
        }
    }
    int largestMul{1};
    int smallestMul{1};
    for(int i{}; i < 3; ++i)
    {
        std::cout << "Largest[" << i << "] = " << l3[i] << std::endl;
        largestMul *= l3[i];
    }
    for(int i{}; i < 3; ++i)
    {
        std::cout << "smallest[" << i << "] = " << s3[i] << std::endl;
        smallestMul *= s3[i];
    }

    std::cout << "smallest 3 multiplied:" << smallestMul << "\nlargest 3 multiplied:" << largestMul << std::endl;
    return;
}