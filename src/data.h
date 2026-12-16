#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

using namespace std;

struct Product {
    string product_id;
    string product_name;
    string category;
    string supplier_id;
    string supplier_name;
    int stock_quantity = 0;
    int reorder_level = 0;
    int reorder_quantity = 0;
    double unit_price = 0.0;
    string date_received;
    string last_order_date;
    string expiration_date;
    string warehouse_location;
    int sales_volume = 0;
    int inventory_turnover_rate = 0;
    string status;
};

vector<Product> readCSV(const string& filename);

#endif