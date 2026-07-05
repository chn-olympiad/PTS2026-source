#include "starmap.h"
#include <cstring>
#include <vector>
#include <iostream>
const int N = 505;
int cs;
void init(int c, int t){
    cs = c;
}
bool vis[N][N];
std::vector < std::vector <int> > ans;
void inv(std::vector <int> a){
    for(int i = 0; i < a.size(); i++){
        for(int j = i + 1; j < a.size(); j++) vis[a[i]][a[j]] ^= 1;
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    if(cs > 4 && cs < 8){
        for(int i = 1; i < n; i++){
            for(int j = i + 1; j <= n; j++) vis[i][j] = false;
        }
        std::vector <int> now;
        now.resize(k);
        ans.clear();
        for(int i = 0; i < m; i++) vis[u[i]][v[i]] = true;
        for(int i = 1; i < n; i++){
            for(int j = i + 1; j < n; j++){
                if(!vis[i][j]){
                    now[0] = i,now[1] = j,now[2] = n;
                    inv(now);
                    ans.push_back(now);
                }
            }
        }
        int las = -1;
        for(int i = 1; i < n; i++){
            if(!vis[i][n]){
                if(las == -1) las = i;
                else{
                    now[0] = las,now[1] = i,now[2] = n;
                    inv(now);
                    ans.push_back(now),las = -1;
                }
            }
        }
        int res = 0;
        for(int i = 1; i < n; i++){
            for(int j = i + 1; j <= n; j++) res += vis[i][j];
        }
        report(res);
        for(auto i : ans) invert(i);
    }


}

/*
g++ /home/noilinux/FJ-SX0079/starmap/grader.cpp /home/noilinux/FJ-SX0079/starmap/starmap.cpp -o /home/noilinux/FJ-SX0079/starmap/starmap -std=gnu++14 -O2 -static

/home/noilinux/FJ-SX0079/starmap/starmap

5 1
6 1 3 20
1 2
*/