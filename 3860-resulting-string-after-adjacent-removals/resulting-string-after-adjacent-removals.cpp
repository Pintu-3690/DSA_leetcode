#include <string>
#include <cmath>

using namespace std;

class Solution {
private:
    bool areConsecutive(char a, char b) const {
        int diff = abs(static_cast<int>(a) - static_cast<int>(b));
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(string s) {
        string st;
        st.reserve(s.size());

        for (char c : s) {
            if (!st.empty() && areConsecutive(st.back(), c)) {
                st.pop_back();
            } else {
                st.push_back(c);
            }
        }

        return st;
    }
};