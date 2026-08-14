#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// requires v sorted ascending; returns the index of target, or -1
int binarySearch(const std::vector<int>& v, int target) {
    int lo = 0, hi = static_cast<int>(v.size());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        
        if (v[mid] == target) {
            return mid;    // return the index found for target
        } else if (v[mid] < target) {
            lo = mid + 1;  // update lower bound
        } else {
            hi = mid;    // update higher bound
        }
    }
    return -1;
}

// reuse for ascending nad descending
void print(const std::string& label, const std::vector<int>& v) {
    std::cout << label;
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
}

// argc is for count (number)
// argv is for an array (a list of strings)
int main(int argc, char* argv[]) {
    // for example argc ./search 7 5 3 9 1 7
    // argv[0]="./search", argv[1]="7", argv[2]="5"
    if (argc < 2) {
        std::cout << "use it like: ./search <target> <numbers...>\n";
        return 1;
    }

    int target = std::stoi(argv[1]);
    std::vector<int> numbers;
    for (int i = 2; i < argc; ++i) {
        numbers.push_back(std::stoi(argv[i]));
    }

    std::sort(numbers.begin(), numbers.end());
    print("sorted asc: ", numbers);

    std::vector<int> desc = numbers;
    std::sort(desc.begin(), desc.end(), [](int a, int b) { return a > b; });
    print("sorted desc:", desc);

    int index = binarySearch(numbers, target);
    std::cout << "find " << target << " -> " << index << '\n';
}