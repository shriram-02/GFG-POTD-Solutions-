class Solution {
public:
    int minTime(vector<int>& times) {
        sort(times.begin(), times.end());

        int n = times.size();
        int ans = 0;

        while (n > 3) {
            int option1 = times[0] + 2 * times[1] + times[n - 1];
            int option2 = 2 * times[0] + times[n - 2] + times[n - 1];

            ans += min(option1, option2);
            n -= 2;
        }

        if (n == 3) {
            ans += times[0] + times[1] + times[2];
        } 
        else if (n == 2) {
            ans += times[1];
        } 
        else if (n == 1) {
            ans += times[0];
        }

        return ans;
    }
};