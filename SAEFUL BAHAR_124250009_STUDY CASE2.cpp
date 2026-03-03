#include <iostream>
using namespace std;
void bubble(string data[], int n) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n-1; j++) {
            if(data[j] > data[j+1]) {
                string tmp = data[j];
                data[j] = data[j+1];
                data[j+1] = tmp;
         }
     }
  }
}
void quick(string data[], int kiri, int kanan) {
    int i = kiri;
    int j = kanan;
    string pivot = data[(kiri+kanan)/2];
    while(i <= j) {
        while(data[i] > pivot) {
            i++;
        }
        while(data[j] < pivot) {
            j--;
        }
        if(i <= j) {
            string tmp = data[i];
            data[i] = data[j];
            data[j] = tmp;
            i++;
            j--;
        }
    }
    if(kiri < j)
        quick(data, kiri, j);
    if(i < kanan)
        quick(data, i, kanan);
}

int main() {
    int jumlah;

    cout << "jumlah mahasiswa: ";
    cin >> jumlah;
    cin.ignore();
    string nama[jumlah];
    for(int i = 0; i < jumlah; i++) {
        cout << "nama ke-" << i+1 << " : ";
        getline(cin, nama[i]);
    }
    string nama2[jumlah];
    for(int i = 0; i < jumlah; i++) {
        nama2[i] = nama[i];
    }
    bubble(nama, jumlah);
    cout << endl;
    cout << "hasil ascending bubble sort" << endl;
    for(int i = 0; i < jumlah; i++) {
        cout << nama[i] << endl;
    }
    quick(nama2, 0, jumlah-1);
    cout << endl;
    cout << "hasil descending quick sort" << endl;
    for(int i = 0; i < jumlah; i++) {
        cout << nama2[i] << endl;
    }
}
