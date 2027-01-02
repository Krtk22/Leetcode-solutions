class Solution {
public:
    int secondHighest(string s) {

        int firstMax = -1, secMax = -1;

        for (char ch : s) {

            if (ch >= '0' && ch <= '9') {

                int d = ch - '0';

                if (d > firstMax) {
                    secMax = firstMax;
                    firstMax = d;
                } else if (d < firstMax && d > secMax) {
                    secMax = d;
                }
            }
        }
        return secMax;
    }
};