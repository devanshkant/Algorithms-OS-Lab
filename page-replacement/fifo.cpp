#include<iostream>
#include<fstream>

int *frames;
int requestedPage;
int f;
int nextVictim;
bool search(const int &targetPage){
    for(int i = 0; i < f; ++i){
        if(frames[i] == targetPage){
            return true;
        }
    }
    return false;
}
void algorithm(){
    std::cout << "Page " << requestedPage << " is requested.\n";
    if(search(requestedPage)){
        std::cout << "Requested page is already present\n";
        return;
    }
    
    if(frames[nextVictim] != 0)
        std::cout << "Victim Page " << frames[nextVictim] << " is replaced with requested Page " << requestedPage << '\n';
    else if(frames[nextVictim] == 0)
        std::cout << "Requested page is put at the empty frame " << nextVictim << '\n';
    
    frames[nextVictim] = requestedPage;

    nextVictim = (nextVictim + 1) % (f);
    std::cout << "Frames = ";
    for(int i = 0; i < f; ++i)
        std::cout << frames[i] << ' ';
    std::cout << '\n';
}

int main(){
    std::ifstream fin("input.txt");
    fin >> f; // no. of frames
    frames = new int[f];
    for(int i = 0; i < f; i++)
        frames[i] = 0;
    // when frames[i] = 0, it means ith frame is currently not having any page
    nextVictim = 0;
    while(fin >> requestedPage){
        algorithm();
    }
    
    delete[] frames;
    return 0;
}