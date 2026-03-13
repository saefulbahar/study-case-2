#include <iostream>
#include <cstdio>
#include <cstring>
#include <iomanip>
using namespace std;
struct Film{
    char name[100];
    double price;
    int year;
    double rating;
};
Film arr[100];
int n = 0;
void loadData(){

    FILE *file = fopen("netfilm_db.txt","r");
    if(file==NULL) return;

    while(fscanf(file," %[^;];%lf;%d;%lf",
        arr[n].name,
        &arr[n].price,
        &arr[n].year,
        &arr[n].rating)!=EOF){
        n++;
    }
    fclose(file);
}
void saveData(){
    FILE *file = fopen("netfilm_db.txt","w");

    for(int i=0;i<n;i++){
        fprintf(file,"%s;%.0lf;%d;%.1lf\n",
        arr[i].name,
        arr[i].price,
        arr[i].year,
        arr[i].rating);
    }
    fclose(file);
}
void showData(){

    cout<<endl;
    cout<<"-------------------------------------------------------------"<<endl;
    cout<<"      N E T F I L M   C O N T E N T   K A T A L O G"<<endl;
    cout<<"-------------------------------------------------------------"<<endl;
    cout<<left<<setw(5)<<"no"
        <<setw(30)<<"judul film"
        <<setw(12)<<"harga"
        <<setw(8)<<"tahun"
        <<setw(8)<<"Reting"<<endl;
    cout<<"-------------------------------------------------------------"<<endl;
    for(int i=0;i<n;i++){
        cout<<left<<setw(5)<<i+1
            <<setw(30)<<arr[i].name
            <<setw(12)<<arr[i].price
            <<setw(8)<<arr[i].year
            <<setw(8)<<arr[i].rating
            <<endl;
    }
    cout<<"-------------------------------------------------------------"<<endl;
}

void addFilm(){

    cin.ignore();

    cout<<"judul film : ";
    cin.getline(arr[n].name,100);

    cout<<"harga  : ";
    cin>>arr[n].price;

    cout<<"tahun : ";
    cin>>arr[n].year;

    cout<<"rating : ";
    cin>>arr[n].rating;

    n++;

    saveData();

    cout<<"film berhasil ditambahkan."<<endl;
}
void bubbleSort(){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(strcmp(arr[j].name,arr[j+1].name)>0){
                Film temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
    cout<<endl<<"katalog berhasil diurutkan berdasarkan Judul."<<endl;
}

int partition(int low,int high){

    double pivot = arr[high].rating;
    int i = low-1;

    for(int j=low;j<high;j++){
        if(arr[j].rating>pivot){
            i++;
            Film temp=arr[i];
            arr[i]=arr[j];
            arr[j]=temp;
        }
    }

    Film temp=arr[i+1];
    arr[i+1]=arr[high];
    arr[high]=temp;

    return i+1;
}

void quickSort(int low,int high){

    if(low<high){
        int pi=partition(low,high);

        quickSort(low,pi-1);
        quickSort(pi+1,high);
    }
}

void linearSearch(){

    char key[100];

    cin.ignore();

    cout<<"Masukkan Judul Film : ";
    cin.getline(key,100);

    int found=0;

    for(int i=0;i<n;i++){
        if(strcmp(arr[i].name,key)==0){
            cout<<"film ditemukan : "<<arr[i].name<<endl;
            found=1;
        }
    }

    if(!found) cout<<"film ga ditemukan"<<endl;
}

void binarySearch(){

    char key[100];

    cin.ignore();

    cout<<"masukkan Judul Film : ";
    cin.getline(key,100);

    bubbleSort();

    int left=0;
    int right=n-1;

    while(left<=right){

        int mid=(left+right)/2;

        int cmp=strcmp(arr[mid].name,key);

        if(cmp==0){
            cout<<"film ada cuy : "<<arr[mid].name<<endl;
            return;
        }

        else if(cmp<0) left=mid+1;

        else right=mid-1;
    }

    cout<<"film ga ada cari yang lain aja jangan cari yang ga ada "<<endl;
}

void dashboard(){

    cout<<endl;
    cout<<"====================================="<<endl;
    cout<<"      NETFILM SYSTEM --- DASHBOARD"<<endl;
    cout<<"====================================="<<endl;
    cout<<"[1] Lihat Katalog Film"<<endl;
    cout<<"[2] urtan rating (quik short)"<<endl;
    cout<<"[3] rutkan abjad (bubble short)"<<endl;
    cout<<"[4] cari film (linear search)"<<endl;
    cout<<"[5] cari film (binary search)"<<endl;
    cout<<"[6] tambah film baru"<<endl;
    cout<<"[0] keluar lalu simpan"<<endl;
}

int main(){

    // membuat file database otomatis jika belum ada
    FILE *file = fopen("netfilm_db.txt","a");
    fclose(file);

    loadData();

    int menu;

    do{

        dashboard();

        cout<<endl<<"pilih Menu > ";
        cin>>menu;

        if(menu==1){
            showData();
        }
        else if(menu==2){
            quickSort(0,n-1);
            cout<<"katalog diurutkan berdasarkan rating tertinggi"<<endl;
        }
        else if(menu==3){
           bubbleSort();
        }
        else if(menu==4){
            linearSearch();
        }
        else if(menu==5){
           binarySearch();
        }
        else if(menu==6){
          addFilm();
        }

    }while(menu!=0);
   saveData();
    cout<<"data berhasil disimpan"<<endl;
}
