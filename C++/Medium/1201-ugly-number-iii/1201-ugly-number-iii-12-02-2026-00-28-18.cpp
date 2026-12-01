typedef long long ll;
class Solution {
public:
    ll count_multiples(ll m,ll a,ll b,ll c,ll ab,ll bc,ll ac,ll abc){
        ll x1=m/a,x2=m/b,x3=m/c,x4=m/ab,x5=m/bc,x6=m/ac,x7=m/abc;
        return x1+x2+x3-x4-x5-x6+x7;
    }
    ll nthUglyNumber(ll n, ll a, ll b, ll c) {
        ll ab=lcm(1LL*a,b),bc=lcm(1LL*b,c),ac=lcm(1LL*a,c),abc=lcm(ab,c);
        ll l=0,r=INT_MAX;
        while(l<r){
            ll m=l+(r-l)/2;
            if(count_multiples(m,a,b,c,ab,bc,ac,abc)>=n){
                r=m;
            }else{
                l=m+1;
            }
        }
        return r;
    }
};