class Cashier {
public:
    int _d,_n,ccc;
    unordered_map<int,int> mp;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        _d=discount,_n=n,ccc=0;
        int z=products.size();
        for(int i=0;i<z;i++) mp[products[i]]=prices[i];
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        int bill=0;
        ccc++;
        int m=product.size();
        for(int i=0;i<m;i++){
            bill+=amount[i]*mp[product[i]];
        }
        return (ccc%_n==0)?((1.0*bill*(100-_d))/100.0):1.0*bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */