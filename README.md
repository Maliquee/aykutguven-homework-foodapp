# PdkProject: Yemek Sipariş Uygulaması

Konsol tabanlı, Yemeksepeti benzeri bir yemek sipariş uygulaması (C++20). Amaç OOP ilkelerini katmanlı bir mimaride göstermek.

## Derleme ve çalıştırma

**CLion:** Projeyi açın, `PdkProject` hedefini çalıştırın.

**Terminal:**

```bash
cmake -S . -B build
cmake --build build
cd build && ./PdkProject
```

Veriler programın çalıştığı klasördeki `users.txt`, `shops.txt`, `orders.txt` dosyalarında tutulur. Dosyalar yoksa ilk çalıştırmada örnek veri oluşturulur. Sıfırdan başlamak için bu üç dosyayı silmek yeterli.

## Örnek kullanıcılar

| Rol | Email | Şifre |
|---|---|---|
| Admin | admin@pdk.com | admin123 |
| ShopOwner (Lezzet Kebap) | ali@pdk.com | 1234 |
| ShopOwner (Pizza Roma) | ayse@pdk.com | 1234 |
| ShopOwner (Tatli Evi) | can@pdk.com | 1234 |
| Customer | mehmet@pdk.com | 1234 |
| Customer | zeynep@pdk.com | 1234 |

Kartlı ödemede kart numarası 16 rakam, son kullanma tarihi `MM/YY` olmalıdır (ör. `1234567812345678`, `12/28`). Süresi geçmiş kartlar reddedilir.

## Menüler

Ana menülerde az seçenek vardır; işlemler ilgili ekranın içindeki alt menüden yapılır. Her işlemden sonra liste güncel haliyle yeniden gösterilir. Geçersiz bir numara girilince hata yazılır ve aynı soru tekrar sorulur (`0` = geri). Alt menülerde yalnızca o an yapılabilecek işlemler görünür.

**Giriş ekranı:** `1. Login`, `2. Register as customer`, `0. Exit`. Giriş yapan kullanıcının rolüne göre aşağıdaki menülerden biri açılır.

**Customer**
1. **Browse shops / add to cart:** mağazalar ortalama puanlarıyla listelenir; mağaza seçilir, ürün numarası ve adet girilerek sepete eklenir. Ürün ekranında `0` mağaza listesine döner. Sepette başka mağazanın ürünü varsa sepetin temizlenmesi sorulur.
2. **View cart / place order:** sepet; alt menüde adet değiştirme, ürün çıkarma, sepeti temizleme ve **sipariş verme** (kapıda ödeme, kredi kartı, banka kartı).
3. **My orders:** tüm siparişler (mağaza, durum, ürünler, puanlandı mı). Puanlanabilir sipariş varsa alt menüde **Rate an order** görünür.

**ShopOwner**
1. **Manage products:** ürün listesi; alt menüde **Add product**, ve ürün varsa **Remove product** (onay sorulur), **Update price**, **Add stock**.
2. **View incoming orders:** siparişler (müşteri, adres, durum, tutar, ödeme, ürünler). Alt menüde ilerletilebilir sipariş varsa **Advance order status** (ör. `Order #2: Received -> Preparing`), iptal edilebilir sipariş varsa **Cancel order** (onay sorulur, stok geri eklenir).

**Admin**
1. **Manage shops:** mağazalar (sahibi, ürün sayısı, puanı); alt menüde **Add shop** (mağaza ve sahibinin hesabı birlikte oluşturulur) ve mağaza varsa **Delete shop** (onay sorulur; sahibinin hesabı silinir, aktif Received / Preparing siparişleri iptal edilir).
2. **List all users:** tüm kullanıcılar, rolleri ve role özel bilgileri.

## Katmanlar

```
Presentation → Business → DataAccess → Entities
```

| Katman | Sınıflar | Görevi |
|---|---|---|
| `Entities/` | Product, CartItem, Cart, OrderStatus, Order, Payment (+ CashOnDelivery, CardPayment, CreditCard, DebitCard), Shop, User (+ Customer, ShopOwner, Admin) | Veri ve nesnenin kendi kuralları |
| `DataAccess/` | IRepository\<T\>, UserRepository, ShopRepository, OrderRepository, FileHelper | Verileri bellekte tutmak, `.txt` dosyasına yazmak / okumak |
| `Business/` | AuthService, CartService, OrderService, ShopService, RatingService, DataSeeder | Birden fazla nesneyi ilgilendiren iş kuralları |
| `Presentation/` | Menu, MainMenu, CustomerMenu, ShopOwnerMenu, AdminMenu, InputHelper | Konsol menüleri ve kullanıcı girişi |

Her katman `CMakeLists.txt` içinde ayrı bir statik kütüphanedir ve yalnızca bir alttaki katmana bağlıdır. Menüler repository'lere doğrudan erişmez; her işlem bir servis üzerinden yapılır.

## OOP ilkeleri kodda nerede?

**Kapsülleme**
- Tüm alanlar `private`, getter'lar `const`.
- `Order`'ın durumu doğrudan değiştirilemez, yalnızca kurala uygun şekilde `advanceStatus()` / `cancel()` ile değişir.
- `User`'ın şifresi dışarı verilmez; yalnızca `checkPassword()` ile kontrol edilir.
- `Product::decreaseStock()` stok yetersizse hata fırlatır; stok negatife düşemez.

**Kalıtım**
- `Customer`, `ShopOwner`, `Admin` → `User`
- `CashOnDelivery`, `CardPayment` → `Payment`; `CreditCard`, `DebitCard` → `CardPayment` (çok seviyeli)
- `MainMenu`, `CustomerMenu`, `ShopOwnerMenu`, `AdminMenu` → `Menu`
- `UserRepository`, `ShopRepository`, `OrderRepository` → `IRepository<T>`

**Çok biçimlilik**
- `Payment::pay()`: `OrderService::placeOrder` hangi ödeme türü olduğunu bilmeden `payment->pay()` çağırır. Kapıda ödeme her zaman kabul edilir, kart ödemeleri kart bilgisini, kredi kartı ek olarak taksiti kontrol eder.
- `User::getRole()` / `getDetails()` / `toFileString()`: Admin kullanıcı listesinde ve dosyaya kayıtta her tür kendi bilgisini üretir.
- `UserRepository` farklı kullanıcı türlerini tek bir `vector<unique_ptr<User>>` içinde tutar.
- `Menu::run()`: döngü bir kez yazıldı; `printOptions()` / `handleChoice()` her menüde farklı çalışır. `MainMenu` girişte rol'e göre doğru menüyü `unique_ptr<Menu>` olarak oluşturur.

**Soyutlama**
- `Payment`, `CardPayment`, `User`, `Menu` ve `IRepository<T>` soyut sınıflardır (saf sanal fonksiyonlar içerir, nesnesi oluşturulamaz).

## İş kuralları (özet)

- Boş sepetle sipariş verilemez; sepetteki adet + eklenen adet stoğu aşamaz.
- Sepet tek mağazaya bağlıdır; başka mağazadan ürün eklenirken sepetin temizlenmesi sorulur.
- Stok sipariş anında tekrar kontrol edilip düşülür.
- Sipariş durumu adım atlamadan ilerler: Received → Preparing → Shipped → Delivered.
- İptal yalnızca Received / Preparing iken yapılabilir; iptalde stoklar geri eklenir.
- Puan yalnızca teslim edilen siparişe ve her siparişe bir kez verilebilir.
- Sipariş içindeki fiyatlar saklandığı için ürün fiyatı sonradan değişse de eski siparişlerin tutarı değişmez.
- Kart numarasının yalnızca son 4 hanesi dosyaya kaydedilir.
