#include<iostream>
#include<fstream>
int *frames;
int *reference_bit;
int n;
int faults = 0;
int hits = 0;
float hit_ratio = 0.f;
int hand = 0;
void print_frames(){
    std::cout << "\nFrames = [";
    for(int i = 0; i < n-1; ++i){
        std::cout << frames[i] << " | ";
    }
    std::cout << frames[n-1] << ']' << '\n';
}
int search(const int &page){
    for(int i = 0; i < n; ++i){
        if(frames[i] == page){
            return i;
        }
    }
    return -1;
}
void LRU_approx(const int &request){
    int found = search(request);
    // HIT
    if(found != -1){
        hits++;
        reference_bit[found] = 1;
        std::cout << "\n Page HIT. \nRequested Page " << request << " is present.\n";
        std::cout << "Faults = " << faults; 
        std::cout << "\nHits = " << hits;
        print_frames();
        return;
    }
    // FAULT
    else{
        std::cout << "\n Page FAULT. \nRequested Page " << request << " is NOT present\n.";
        faults++;
        // maybe any of the frames is empty
        int idx = -1;
        for(int i = 0; i < n; ++i){
            if(frames[i] == 0){
                idx = i;
                break;
            }
        }
        if(idx != -1){
            frames[idx] = request;
            reference_bit[idx] = 1; // because the page has just been referenced
            print_frames();
            return;
        }
        else if(idx == -1){
            while(true){
                if(reference_bit[hand] == 0){
                    frames[hand] = request;
                    reference_bit[hand] = 1;
                    hand = (hand + 1)%n;
                    break;
                }
                else{
                    reference_bit[hand] = 0;
                    hand = (hand + 1)%n;
                }
            }
        }
        std::cout << "Faults = " << faults; 
        std::cout << "\nHits = " << hits;
        print_frames();
    }
}
int main(){
    std::ifstream fin("input.txt");
    fin >> n;
    frames = new int[n]();
    reference_bit = new int[n]();
    int request;
    while(fin >> request){
        LRU_approx(request);
    }
    fin.close();
    if(hits+faults > 0){
        hit_ratio = hits*1.f/(hits+faults);
    }
    std::cout << "\nFaults = " << faults;
    std::cout << "\nHits = " << hits;
    std::cout << "\nHit Raio = " << hit_ratio << '\n';
    delete[] frames;
    delete[] reference_bit;
    return 0;
}