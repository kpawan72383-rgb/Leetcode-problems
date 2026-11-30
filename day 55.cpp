class Cashier {
private:
    int n;
    int discount;
    long long customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        for (int i = 0; i < (int)products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        ++customerCount;
        long long subtotal = 0;
        for (int j = 0; j < (int)product.size(); ++j) {
            subtotal += 1LL * priceMap[product[j]] * amount[j];
        }

        double result = static_cast<double>(subtotal);
        if (customerCount % n == 0) {
            result = result * ((100.0 - discount) / 100.0);
        }
        return result;
    }
};
