typedef long long ll;
const ll maxi = 100000;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        ll mn1 = LLONG_MAX, mn2 = LLONG_MAX;
        ll mx1 = LLONG_MIN, mx2 = LLONG_MIN;

        for (ll x : nums) {
            // Two smallest
            if (x < mn1) {
                mn2 = mn1;
                mn1 = x;
            } else if (x < mn2) {
                mn2 = x;
            }

            // Two largest
            if (x > mx1) {
                mx2 = mx1;
                mx1 = x;
            } else if (x > mx2) {
                mx2 = x;
            }
        }

        ll p1 = mx1 * mx2;
        ll p2 = mn1 * mn2;
        ll p3 = mn1 * mx1;

        return max({p1 * maxi, p2 * maxi, -p3 * maxi});
    }
};