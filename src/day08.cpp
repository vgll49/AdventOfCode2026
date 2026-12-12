#include <iostream>
#include <string>
#include <algorithm>

int main()
{
    std::cout << "🎄Hello Day 07🎄" << '\n';

    std::string seed = "abcde";
    long pw_start = 100000000000060;  
    int pw_length = 8;
    
    std::cout << std::string{}.max_size() << '\n';
    std::cout << std::string{}.max_size()-pw_start << '\n';

    size_t target_size = pw_start + pw_length;
    
    int n = 1;
    int step = 1;
    
    long deleted_indices = 0;

    std::string algorithm_str = seed;
    while(algorithm_str.size() + deleted_indices < target_size)
    {

        //std::cout << "Step: " << step++ << '\n';
        // when string does not need some indices anymore, just get rid of them, and adapt n or substract smth from the -n
        // deleted indices var or smth like this
        
        

        if(n != 1) algorithm_str = algorithm_str.substr(1);;
        
        
        deleted_indices = n-1;

        //std::cout << algorithm_str.size() << '\n';

        //std::cout << "n - indices: " << n-deleted_indices << '\n';

        std::string substring = algorithm_str.substr(0, n);

        algorithm_str.reserve(algorithm_str.size() + substring.size());

        for (auto it = substring.rbegin(); it != substring.rend(); ++it)
        {
            algorithm_str += *it;
        }
        //std::cout << "added substring: " << algorithm_str.substr(algorithm_str.size()-substring.size()) << '\n';

        //std::cout << "with n: " << n << " algo str: " << algorithm_str << '\n';

        n++;
    }

    std::cout << "loop done" << '\n';

    std::cout << "password: " << algorithm_str.substr(pw_start-1-deleted_indices, pw_length) << '\n';

    
    // --- PART ONE LOOP ---

    // while(algorithm_str.size() < target_size)
    // {

    //     std::string substring = algorithm_str.substr(n-1, n);

        



    //     for(int i = substring.size()-1; i >= 0 ; --i)
    //     {

    //         algorithm_str += substring[i];
            
    //     }

    //     n++;
    // }
}