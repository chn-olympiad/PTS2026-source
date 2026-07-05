#include "perm.h"
#include <cstring>
#include <iostream>
const int N = 3e4 + 5;
int cs;
void init(int c, int t){
    cs = c;
}
bool vis[N];
std::vector<int> perm(int n){
    if(cs < 9){
        std::vector <int> res;
        res.resize(n);
        for(int i = 0; i < n; i++) vis[i] = false,res[i] = -1;
        int l = 0,r = n - 1;
        while(l < r){
            int mid = (l + r) >> 1;
            if(query(l,mid) == 0) l = mid + 1;
            else r = mid;
        }
        res[l] = 0,vis[0] = true;
        int now = 1,nl,nr,typ;
        while(l > 0 || r < n - 1){
            if(l < r) now = query(l,r);
            if(l == 0) typ = 1;
            else if(query(0,l) == now) typ = 1;
            else typ = 0;

            if(typ == 0){
                nl = 0,nr = l - 1;
                while(nl < nr){
                    int mid = (nl + nr) >> 1;
                    if(query(mid + 1,r) == now) nr = mid;
                    else nl = mid + 1;
                }
                res[nl] = now,l = nl,vis[now] = true;
            }
        }
        int val = 0,top = 0;
        while(val < n){
            while(vis[val] && val < n) ++val;
            while(res[top] != -1 && top < n) ++top;
            if(val < n && top < n) res[top] = val,vis[val] = true;
        }
        return res;
    }else if(cs == 9 || cs == 10){
        std::vector <int> res,inp;
        res.resize(n),inp.resize(n);
        for(int i = 0; i < n; i++) vis[i] = false,res[i] = -1;
        for(int i = 1; i < n; i++) inp[i] = query(0,i);
        int top = 0,val = 0;
        res[0] = 0,vis[0] = true,inp[0] = 1;
        for(int i = 1; i < n; i++){
            if(inp[i] != inp[i - 1]) res[i] = inp[i - 1],vis[inp[i - 1]] = true;
        }
        while(val < n){
            while(vis[val] && val < n) ++val;
            while(res[top] != -1 && top < n) ++top;
            if(val < n && top < n) res[top] = val,vis[val] = true;
        }
        return res;
    }else if(cs == 11 || cs == 12){
        std::vector<int> res(n);
        int top1 = 0,top2 = n - 1,inp = n;
        while(inp != 0){
            if(top1 == n - 1){
                res[top1] = 0;
                return res;
            }
            inp = query(top1 + 1,n - 1);
            res[top1] = inp;
            ++top1;
        }
        while(top2 >= top1){
            inp = query(0,top2 - 1);
            res[top2] = inp;
            --top2;
        }
        return res;
    }
}
/*
g++ /home/noilinux/FJ-SX0079/perm/grader.cpp /home/noilinux/FJ-SX0079/perm/perm.cpp -o /home/noilinux/FJ-SX0079/perm/perm -std=gnu++14 -O2 -static

/home/noilinux/FJ-SX0079/perm/perm

9 1
6
0 3 1 5 2 4

9 4
9
0 8 6 7 1 5 2 3 4
10
0 1 2 3 4 5 6 7 8 9
10
0 9 1 8 2 7 3 4 6 5
10
0 2 6 1 4 3 5 8 7 9

11 3
8
7 6 5 3 0 1 2 4
8
6 3 1 0 2 4 5 7
8
7 6 5 4 3 2 1 0
*/
