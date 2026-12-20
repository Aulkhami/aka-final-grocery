# Grocery Inventory and Sales Dataset: Sort by Stock
Fitur urutkan produk berdasarkan Jumlah Stok, perbandingan efisiensi & kompleksitas algoritma Insertion Sort (Iteratif) dan Merge Sort (Rekursif). Studi kasus ini membahas fitur pengurutan produk berdasarkan jumlah stok pada aplikasi manajemen inventori minimarket. Fitur ini dibuat agar staf gudang lebih mudah memprioritaskan barang yang stoknya menipis sehingga bisa segera restock. Aplikasi ini dibuat berbasis CLI, menggunakan bahasa C++ untuk pengujian algoritma dan Python untuk visualisasi hasil uji, dengan memakai Grocery Inventory and Sales Dataset dari Kaggle sebanyak 990 data asli yang diperbanyak menjadi 50.000 data produk. Di sini kami membandingkan algoritma Insertion Sort (iteratif) dan Merge Sort (rekursif) yang dibuat sendiri pada ukuran data n = 100 sampai 10.000 di skenario Best, Average, dan Worst Case untuk melihat perbandingan waktu eksekusinya.

Poster: https://lms.telkomuniversity.ac.id/pluginfile.php/629790/assignsubmission_onlinetext/submissions_onlinetext/1444360/Tubes-AKA_Kelompok-6.pdf?time=1797695905409

## Anggota
- Aulia Rakha Ilhami (109092530005)
- Dean Prayoga Islamay (109092500001)
- Diandra Fahmi Arief Hanggara (109092500016)
- Rifki Nauval Dzaki (109092500002)

## Algoritma Sorting
### Insertion Sort (Iteratif)
Algoritma ini bekerja dengan cara mengecek dan "menggeser" setiap elemen dalam array sampai elemen tersebut berada di urutan yang seharusnya. Insertion Sort unggul ketika jumlah data sedikit, atau saat data sudah/hampir terurut. Sorting ini cocok digunakan dalam studi kasus saat terjadi perubahan data sedikit pada data yang sudah terurut, seperti pembaruan stok salah satu produk atau pendaftaran satu produk baru.

**Kompleksitas**
- Best Case: O(n)
- Average Case: O(n^2)
- Worst Case: O(n^2)

### Merge Sort (Recursive)
Algoritma ini menggunakan teknik _divide and conquer_ dengan cara memecahkan data menjadi bagian-bagian kecil lalu menyatukannya kembali sesuai dengan urutan ascending atau descending. Merge Sort merupakan algoritma rekursif yang memiliki fungsi rekursi T(n) = 2T(n/2) + n, sehingga didapatkan kompleksitas O(n log n) untuk seluruh kasus. Merge Sort unggul dalam rata-rata kasus, terutama ketika jumlah data cukup besar. Sorting ini cocok untuk mengurutkan data produk berukuran besar yang awalnya masih berurutan acak tidak berdasarkan stok.

**Kompleksitas**
- Best Case: O(n log n)
- Average Case: O(n log n)
- Worst Case: O(n log n)

## How to Run
### Python Setup
Requirements:
- Python 3.14
- C++ 20

(run everything in repo root dir)

Setup venv
```
python -m venv .venv
```

Activate venv (Windows Powershell)
```
.venv\Scripts\Activate.ps1
```

Activate venv (Windows)
```
.venv\Scripts\Activate.bat
```

Activate venv (Linux)
```
source .venv\Scripts\activate
```

Install dependencies
```
pip install -r requirements.txt
```

#### Windows
Compile source code
```
g++ src/*.cpp -o output/main.exe
```
Run the program
```
./output/main.exe <asc/dsc> <input size(n)> <sample size (optional)>
```

#### Linux
Compile source code
```
g++ src/*.cpp -o output/main
```
Run the program
```
./main <asc/dsc> <input size(n)> <sample size (optional)>
```
