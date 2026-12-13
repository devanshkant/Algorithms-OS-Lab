#include<iostream>
#include<fstream>
int *frames;
int *last_used;
int timestamp;
int n;
int faults = 0;
int hits = 0;
float hit_ratio = 0.f;
void print_frames(){
    std::cout << "\nFrames = [";
    for(int i = 0; i < n-1; ++i){
        std::cout << frames[i] << " | ";
    }
    std::cout << frames[n-1] << ']' << '\n';
}
int search(int page){
    for(int i = 0; i < n; ++i){
        if(frames[i] == page){
            return i;
        }
    }
    return -1;
}
void LRU(int request){
    int found = search(request);
    if(found != -1){ // if the page is present
        std::cout << "Requested page " << request << " is already present\n";
        hits++;
        last_used[found] = timestamp;
        std::cout << "hits = " << hits;
        std::cout << "\nfaults = " << faults;
        print_frames();
        return;
    }
    else{
        // searching for the value of i for least last_used[]
        std::cout << "Requested Page " << request << " is not present.\n";
        faults++;
        int idx = -1;
        for(int i = 0; i < n; ++i){
            if(frames[i] == -1){
                idx = i;
                break;
            }
        }
        if(idx == -1){
            int mini = last_used[0];
            idx = 0;
            for(int i = 1; i < n; ++i){
                if(last_used[i] < mini){
                    idx = i;
                    mini = last_used[i];
                }
            }

        }
        // now idx contains the required timestamp_stamp index
        last_used[idx] = timestamp;
        frames[idx] = request;
        std::cout << "hits = " << hits;
        std::cout << "\nfaults = " << faults;
        print_frames();
        return;
    }
}
int main(){
    timestamp = 0;
    std::ifstream fin("input.txt");
    fin >> n;
    frames = new int[n];
    for(int i = 0; i < n; ++i)
        frames[i] = -1;
    last_used = new int[n]();
    int request;
    while(fin >> request){
        timestamp++;
        LRU(request);
    }
    std::cout << "Hit Ratio is = " << hits*1.f/((hits + faults)*1.f) << '\n';
    delete[] frames;
    delete[] last_used;
    return 0;
}