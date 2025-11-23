include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

struct Student {
    int id;
    string name;
    int marks;
    string course;
};

class HashTable {
public:
    vector<vector<Student>> table;
    int size;
    HashTable(int s) { size = s; table.resize(size); }
    int hashFunc(int id) { return id % size; }
    void insertStudent(Student s) {
        int h = hashFunc(s.id);
        table[h].push_back(s);
    }
    Student* searchHash(int id) {
        int h = hashFunc(id);
        for (auto &x : table[h]) if (x.id == id) return &x;
        return nullptr;
    }
};

Student* sequentialSearch(vector<Student> &arr, int id) {
    for (auto &x : arr) if (x.id == id) return &x;
    return nullptr;
}

Student* binarySearch(vector<Student> &arr, int id) {
    int l = 0, r = arr.size() - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m].id == id) return &arr[m];
        else if (arr[m].id < id) l = m + 1;
        else r = m - 1;
    }
    return nullptr;
}

void heapify(vector<Student> &arr, int n, int i) {
    int largest = i;
    int l = 2*i+1, r = 2*i+2;
    if (l < n && arr[l].marks > arr[largest].marks) largest = l;
    if (r < n && arr[r].marks > arr[largest].marks) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<Student> &arr) {
    int n = arr.size();
    for (int i = n/2-1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n-1; i >= 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

int partitionQ(vector<Student> &arr, int low, int high) {
    int p = arr[high].marks;
    int i = low-1;
    for (int j = low; j < high; j++) {
        if (arr[j].marks <= p) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i+1;
}

void quickSort(vector<Student> &arr, int low, int high) {
    if (low < high) {
        int pi = partitionQ(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

int getMaxRoll(vector<Student> &arr) {
    int mx = arr[0].id;
    for (auto &x : arr) if (x.id > mx) mx = x.id;
    return mx;
}

void countSort(vector<Student> &arr, int exp) {
    vector<Student> output(arr.size());
    int count[10] = {0};
    for (auto &x : arr) count[(x.id/exp)%10]++;
    for (int i = 1; i < 10; i++) count[i] += count[i-1];
    for (int i = arr.size()-1; i >= 0; i--) {
        output[count[(arr[i].id/exp)%10]-1] = arr[i];
        count[(arr[i].id/exp)%10]--;
    }
    arr = output;
}

void radixSort(vector<Student> &arr) {
    int m = getMaxRoll(arr);
    for (int exp = 1; m/exp > 0; exp *= 10) countSort(arr, exp);
}

int main() {
    cout << "2401840002 Muskan\n";
    HashTable ht(10);
    vector<Student> list = { {3,"A",88,"C"}, {1,"B",76,"C"}, {5,"C",91,"D"}, {2,"D",65,"E"} };
    for (auto &s : list) ht.insertStudent(s);
    Student* s1 = sequentialSearch(list, 5);
    if (s1) cout << s1->name << " " << s1->marks << "\n";
    Student* s2 = binarySearch(list, 3);
    if (s2) cout << s2->name << " " << s2->marks << "\n";
    heapSort(list);
    cout << list[0].marks << " ";
    quickSort(list,0,list.size()-1);
    cout << list[0].marks << " ";
    radixSort(list);
    cout << list[0].id << "\n";
}
