class Solution {
public:
    int secondHighest(string s) {
        int largest = -1;
        int second_largest = -1;
        for (int i = 0; i < s.length(); i++) {
            unsigned char ch = static_cast<unsigned char>(s[i]);
            if (!isdigit(ch)) {
                continue;
            }
            int d = s[i] - '0';
            if (d > largest) {
                second_largest = largest;
                largest = d;
            } else if (d < largest && d > second_largest) {
                second_largest = d;
            }
        }
        return second_largest;
    }
};