/* Original Solution 1 */
class Cashier {
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        mod = n;
        seq = 0;
        nthDiscount = static_cast<double>(discount);

        int kinds = 204;
        priceLabel = make_unique<int[]>(kinds);
        auto ptr = priceLabel.get();

        for (size_t i = 0; i < products.size(); i++) {
            int price = prices[i];
            int id = products[i];

            ptr[id] = price;
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;
        int num = product.size();
        auto ptr = priceLabel.get();

        for (int i = 0; i < num; i++) {
            int id = product[i];
            int cnt = amount[i];

            bill += static_cast<double>(ptr[id]) * cnt;
        }

        seq = (++seq) % mod;
        if (seq == 0) {
            bill -= 1.0 * nthDiscount * bill / 100.0;
        }

        return bill;
    }
    unique_ptr<int[]> priceLabel;
    int seq;
    int mod;
    double nthDiscount;
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */



 /* Official Solution 1 */
 class Cashier {
    unordered_map<int, int> product_to_price;
    int customers = 0; // 顾客个数
    int n;
    double discount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        for (int i = 0; i < products.size(); i++) {
            product_to_price[products[i]] = prices[i];
        }
        this->n = n;
        this->discount = 1 - discount / 100.0;
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;
        for (int i = 0; i < product.size(); i++) {
            bill += product_to_price[product[i]] * amount[i];
        }

        customers++;
        if (customers % n == 0) { // 第 n,2n,3n,... 个顾客会得到 discount 的折扣
            bill *= discount;
        }

        return bill;
    }
};
