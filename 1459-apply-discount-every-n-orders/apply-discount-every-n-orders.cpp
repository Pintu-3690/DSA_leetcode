class Cashier {
private:
    int n;
    double discountFactor;
    long long customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discountFactor = (100.0 - discount) / 100.0;
        this->customerCount = 0;
        priceMap.reserve(products.size());
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++customerCount;
        long long subtotal = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += static_cast<long long>(priceMap[product[i]]) * amount[i];
        }
        double total = static_cast<double>(subtotal);
        if (customerCount % n == 0) {
            total *= discountFactor;
        }
        return total;
    }
};