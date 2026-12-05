#include <iostream>
#include <queue>
#include <utility>
#include <map>
#include <string>
#include <fstream>
#include <limits>
#include <cstdarg>
#include <sstream>

void day1();
void day2();
void day3();
void day4(); // <- Progress
void day5();
void day6();
void day7();
void day8();
void day9();
void day10();
void day11();
void day12();

int main()
{
    try
    {
        day5();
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

void day2()
{
    std::fstream fs("day2.txt");

    if(!fs.is_open())
    {
        std::cerr << "Error: unable to open file" << std::endl;
        throw;
    }

    int count{};
    char c;
    char lastC = 'r';
    // r o y g b v
    std::map<char, int> valMap;
    valMap['r'] = 0;
    valMap['o'] = 1;
    valMap['y'] = 2;
    valMap['g'] = 3;
    valMap['b'] = 4;
    valMap['v'] = 5;
    int countMap[6]{};

    while(fs.get(c))
    {
        int dist = valMap[c] - valMap[lastC];
        ++countMap[valMap[c]];
        lastC = c;
        if(dist < 1)
            dist += 6;
        count += dist;
    }
    fs.close();

    int maxDist{countMap[0] * 6};
    int lostDist{1};
    for(int i{5}; i > 0; --i)
    {
        if(countMap[i] != 0)
        {
            maxDist -= lostDist;
            lostDist = 0;
            maxDist += countMap[i] * 6;
        }
        lostDist += 1;
    }

    std::cout << "Total steps: " << count << ", Max Steps: " << maxDist << std::endl;
    return;
}

void day3()
{
    std::fstream fs("day3.txt");

    if(!fs.is_open())
    {
        std::cerr << "Error: unable to open file" << std::endl;
        throw;
    }
    std::vector<std::vector<bool>> walls;
    std::vector<std::vector<size_t>> wallPos;
    
    std::string line{};
    while(std::getline(fs, line))
    {
        walls.push_back(std::vector<bool>{});
        wallPos.push_back(std::vector<size_t>{});
        size_t yCount{walls.size() - 1};
        for(auto& ch : line)
        {
            bool isWall = (ch == '#');
            if(isWall)
                wallPos[yCount].push_back(walls[yCount].size());
            walls[yCount].push_back(isWall);
        }
    }
    fs.close();

    auto printWall = [](int c, ...){
        va_list args;
        va_start(args, c);
        for(int i{}; i < c; ++i)
        {
            size_t x = va_arg(args, size_t);
            size_t y = va_arg(args, size_t);
            std::printf("Pos %i: {%llu, %llu}\n", i, x, y); 
        }
        va_end(args);
    };

    size_t yDim = walls.size(), xDim = walls[0].size();

    size_t count{};
    for(size_t y{}; y < yDim; ++y)
    {
        for(size_t i{}; i < wallPos[y].size(); ++i)
        {
            size_t left = wallPos[y][i];
            // Same Y Pos
//            for(size_t i2{i + 1}; i2 < wallPos[y].size(); ++i2)
//            {
//                size_t right = wallPos[y][i2];
//                size_t xDist = right - left;
//                if(y + xDist < yDim
//                    && walls[y + xDist][left]
//                    && walls[y + xDist][right])
//                    {
//
//                        ++count;
//                    }
//            }
            // How far the top left is away from wall = how much can rotate by
            for(size_t y2{y + 1}; y2 < yDim && y2 - y < left + 1; ++y2)
            {
                size_t yDist = y2 - y;
                for(size_t i2{}; i2 < wallPos[y2].size(); ++i2)
                {
                    size_t right = wallPos[y2][i2];
                    if(right < left) // Invalid Right point
                        continue;
                    size_t xDist = right - left;
                    // Opposite to first point
                    if(y2 + xDist < yDim 
                        && walls[y + xDist][left - yDist]
                        && walls[y2 + xDist][right - yDist])
                        {
                            printWall(4, left, y, right, y2, left - yDist, y + xDist, right - yDist, y2 + xDist);
                            ++count;
                        }
                }
            }
        }
    }

    std::cout << "Total Squares:" << count << std::endl; 
}

void day4()
{
    std::fstream fs("day4.txt");

    if(!fs.is_open())
    {
        std::cerr << "Error: unable to open file" << std::endl;
        throw;
    }
    std::vector<std::string> barcodes;
    barcodes.push_back("");
    std::string line{};
    while(std::getline(fs, line))
    {
        //barcodes.push_back(line);
        barcodes[0].append(line);
    }
    fs.close();

    size_t total_instr{};
    for(auto line : barcodes)
    {
        // roygbv -> q
        std::string substr = "q";
        for(size_t i{}; i < line.size();)
        {
            if(line.at(i) == '?')
            {
                ++i;
                continue;
            }
            size_t substrPos = i % substr.size();
            if(substr[substrPos] == 'q')
                substr[substrPos] = line.at(i);
            else if(substr[substrPos] != line.at(i))
            {
                size_t len = substr.size() + 1;
                substr = std::string(len, 'q');
                i = 0;
                continue;
            }
            ++i;
        }
        total_instr += substr.size();
        std::cout << "Instructions Count: " << substr.size() << std::endl;
    }
    std::cout << "Total Instructions Count: " << total_instr << std::endl;
}

void day5()
{
    std::fstream fs("day5.txt");

    if(!fs.is_open())
    {
        std::cerr << "Error: unable to open file" << std::endl;
        throw;
    }
    class op{
        public:
        op(std::string s)
        {
            s = s.substr(1, s.size() - 2);
            if(s == "bksp")
                behaviour = 'b';
            else if(s == "oct")
                behaviour = 'o';
            else if(s[0] == '/')
            {
                behaviour = 'd';
                val = stoi(s.substr(1));
            }
            else if(s[0] == '*')
            {
                behaviour = 'm';
                val = stoi(s.substr(1));
            }
            else if(s.find("->") != std::string::npos)
            {
                behaviour = 'r';
                val = stoi(s.substr(0, s.find("->")));
                val2 = stoi(s.substr(s.find("->") + 2));
            }
            else
            {
                behaviour = 'a';
                val = stoi(s);
            }
        }
        int operator()(int in) const
        {
            int out{};
            switch(behaviour)
            {
                case 'b':
                    out = in / 10;
                break;
                case 'o':
                {
                    int pow = 1;
                    while(in > 0)
                    {
                        int v = in % 8;
                        in /= 8;
                        out += v * pow;
                        pow *= 10;
                    }
                }
                break;
                case 'd':
                    out = in / val;
                break;
                case 'm':
                    out = in * val;
                break;
                case 'a':
                    out = in * 10 + val;
                break;
                case 'r':
                {
                    int pow = 1;
                    if(in == 0 && val == 0)
                        out = val2;
                    while(in > 0)
                    {
                        int v = in % 10;
                        in /= 10;
                        if(v == val)
                            out += val2 * pow;
                        else
                            out += v * pow;
                        pow *= 10;
                    }
                }
                break;
            }
            return out;
        }
        private:
        int val{};
        int val2{};
        char behaviour{};
    };

    std::vector<op> ops;

    std::string line{};
    while(std::getline(fs, line))
    {
        std::stringstream ss(line);
        std::string word;

        while (ss >> word)
        {
            ops.push_back(op{word});
        }
    }
    fs.close();

    std::map<int, int> dp; // value & steps
    std::queue<std::pair<int, int>> queue;
    dp[0] = 0;
    queue.emplace(0, 0);

    while(!queue.empty())
    {
        int val = queue.front().first;
        int steps = queue.front().second + 1;
        queue.pop();
        //if(steps > 3)
        //    continue;
        for(const auto& o : ops)
        {
            int newVal = o(val);
            if(newVal / 10000 > 0)
                continue;
            if(dp.find(newVal) == dp.end())
            {
                dp[newVal] = steps;
                queue.emplace(newVal, steps);
            }
            if(dp[newVal] > steps)
            {
                dp[newVal] = steps;
                queue.emplace(newVal, steps);
            }
        }
    }
        

    int sumDP{};
    for(auto i: dp)
        sumDP += i.first;
    std::cout << "Number of operations: " << dp.size() << " Sum: " << sumDP << std::endl;
}

void day6()
{

}

void day7()
{

}

void day8()
{

}

void day9()
{

}

void day10()
{

}

void day11()
{

}

void day12()
{

}