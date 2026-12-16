# Grocery Inventory and Sales Dataset: Sort by Stock
Fitur urutkan produk berdasarkan Jumlah Stok, perbandingan efisiensi/kompleksitas algoritma Insertion Sort (Iteratif) dan Merge Sort (Rekursif)

## Anggota
- Aulia Rakha Ilhami (109092530005)
- Dean Prayoga Islamay (109092500001)
- Diandra Fahmi Arief Hanggara (109092500016)
- Rifki Nauval Dzaki (109092500002)

## Algoritma Sorting
### Insertion Sort (Iteratif)
lorem ipsum sit dolor amet

**Kompleksitas**
- Best Case: O(n)
- Average Case: O(n^2)
- Worst Case: O(n^2)

### Merge Sort (Recursive)
lorem ipsum sit dolor amet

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
