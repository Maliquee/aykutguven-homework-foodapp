#include "CashOnDelivery.h"
using namespace std;

CashOnDelivery::CashOnDelivery(double amount) : Payment(amount) {}

// Ödeme kapıda yapılacağı için sipariş anında her zaman kabul edilir
bool CashOnDelivery::pay() { return true; }

string CashOnDelivery::getType() const { return "Cash on Delivery"; }
