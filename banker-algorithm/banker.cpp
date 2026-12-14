#include<iostream>
#include<fstream>
class list{
public:
    int val;
    list *next;
    void print_list(){
        list *temp = this;
        while(temp->next != nullptr){
            std::cout << temp->val << "->";
            temp = temp->next;
        }
        std::cout << temp->val << '\n';
    }
    list(){
        val = 0;
        next = nullptr;
    }
    list(const int &value){
        this->val = value;
        this->next = nullptr;
    }
};
void add_node(list *&root, const int &nx){
    list *newNode = new list(nx);
    if(root == nullptr){
        root = newNode;
        return;
    }
    list *temp = root;
    while(temp != nullptr){
        if(temp->next == nullptr){
            temp->next = newNode;
            return;
        }
        else{
            temp = temp->next;
        }
    }
}
int n, m; // n processes, m resources
int *avail;
int **max;
int **alloc;
int **need;
bool *finish;
int *work;
list *safe_sequence = nullptr;
void banker(){
    bool unsafe = false;
    bool progress = true;
    // the loop will re-scan only as long as at least one new process finishes
    // and exit as soon as no more progress is possible.
    while (progress) {
        progress = false;
        for (int p = 0; p < n; ++p) {
            if (finish[p]) // if the process is already finished, continue
                continue;
            bool flag = true;
            for (int res = 0; res < m; ++res) {
                if (need[p][res] > work[res]) {
                    flag = false;
                    break;
                }
            }
            // if the current process 'p' has more need than available, then continue
            if (not flag) 
                continue;
            // otherwise add the allocated resources to the work array
            for (int res = 0; res < m; ++res)
                work[res] += alloc[p][res];
            // mark p as finished
            finish[p] = true;
            // add p to safe_sequence
            add_node(safe_sequence, p);
            // mark progress as true again only after all the previous steps have executed, i.e., p is added to safe_sequence
            // otherwise progress stays false and outer loop breaks and the system is declared unsafe
            progress = true;
        }
    }

    for(int i = 0; i < n; ++i)
        if(not finish[i]) 
            unsafe = true;

    if (safe_sequence != nullptr and not unsafe) {
        std::cout << "\nSafe Sequence is : ";
        safe_sequence->print_list();
    }
    if (unsafe)
        std::cout << "\nThe system is not safe. Deadlock is possible.\n";
}   
int main(){
    std::ifstream fin("input.txt");
    fin >> n >> m;
    avail = new int[m];
    // INPUT - AVAIL
    for(int i = 0; i < m; ++i)
        fin >> avail[i];
    work = new int[m];

    for(int i = 0; i < m; ++i)
        work[i] = avail[i];
    
    max   = new int*[n];
    need  = new int*[n];
    alloc = new int*[n];
    for(int i = 0; i < n; ++i){
        max[i]   = new int[m];
        need[i]  = new int[m];
        alloc[i] = new int[m];
    }
    // INPUT - ALLOC
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            fin >> alloc[i][j];
        }
    }
    // INPUT - MAX
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            fin >> max[i][j];
        }
    }
    fin.close();
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }
    finish = new bool[n];
    for(int i = 0; i < n; ++i)
        finish[i] = false;
    banker();

    delete[] finish;
    delete[] avail;
    delete[] work;
    for(int i = 0; i < n; ++i){
        delete[] alloc[i];
        delete[] max[i];
        delete[] need[i];
    }
    delete[] max;
    delete[] alloc;
    delete[] need;
    list *cur = safe_sequence;
    while(cur){
        list *temp = cur;
        cur = cur->next;
        delete temp;
    }
    return 0;
}