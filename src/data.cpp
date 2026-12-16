#include "data.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

double parsePrice(string s) {
    if (!s.empty() && s[0] == '$') {
        s.erase(0, 1);
    }
    return s.empty() ? 0.0 : stod(s);
}

int parseInt(const string &s) { return s.empty() ? 0 : stoi(s); }

vector<Product> readCSV(const string &filename) {
    vector<Product> products;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename << "\n";
        return products;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string token;
        Product p;

        getline(ss, p.product_id, ',');
        getline(ss, p.product_name, ',');
        getline(ss, p.category, ',');
        getline(ss, p.supplier_id, ',');
        getline(ss, p.supplier_name, ',');

        getline(ss, token, ',');
        p.stock_quantity = parseInt(token);
        getline(ss, token, ',');
        p.reorder_level = parseInt(token);
        getline(ss, token, ',');
        p.reorder_quantity = parseInt(token);
        getline(ss, token, ',');
        p.unit_price = parsePrice(token);

        getline(ss, p.date_received, ',');
        getline(ss, p.last_order_date, ',');
        getline(ss, p.expiration_date, ',');
        getline(ss, p.warehouse_location, ',');

        getline(ss, token, ',');
        p.sales_volume = parseInt(token);
        getline(ss, token, ',');
        p.inventory_turnover_rate = parseInt(token);
        getline(ss, p.status, ',');

        if (!p.status.empty() && p.status.back() == '\r') {
            p.status.pop_back();
        }

        products.push_back(p);
    }

    return products;
}