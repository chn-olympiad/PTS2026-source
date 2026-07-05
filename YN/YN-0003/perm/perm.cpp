#include <bits/stdc++.h>
#include "perm.h"
//typedef long long ll;
int pva[30006],pvf[106][106],pvN,pvTid,pvid0;
bool pvbo[30006],pvbl,pvbol[30006];
std::vector<int>pvans;
/*
int a[30006],cnt;
bool bo[30006];*/
void init(int c, int t){
    pvTid=c;
    return;
}
void pvdfs(int x){
    if (pvbl){
        return;
    }
    if (x>=pvN){
        for (int i=0;i<pvN;i++){
            pvans.push_back(pva[i]);
        }
        pvbl=1;
        return;
    }
    if (pvid0==x){
        pvdfs(x+1);
        return;
    }
    for (int i=1;i<pvN;i++){
        if (!pvbo[i]){
            pvbo[i]=1;
            pva[x]=i;
            for (int u=0;u<pvN;u++){
                pvbol[u]=0;
            }
            int num=0;
            bool pvb=1;
            for (int u=x;u>=0;u--){
                pvbol[pva[u]]=1;
                while(pvbol[num]){
                    ++num;
                }
                if (pvf[u][x]!=num){
                    pvb=0;
                    break;
                }
            }
            if (pvb)
                pvdfs(x+1);
            pvbo[i]=0;
            if (pvbl){
                return;
            }
        }
    }
}
/*
int query(int x,int y){
    ++cnt;
    int num=0;
    for (int i=0;i<pvN;i++){
        bo[i]=0;
    }
    for (int i=x;i<=y;i++){
        bo[a[i]]=1;
        while(bo[num]){
            ++num;
        }
    }
    return num;
}*/
std::vector<int> perm(int n){
    pvN=n;
    if (pvTid>=9 && pvTid<=10){
        for (int i=0;i<pvN;i++){
            pvbo[i]=0;
            pva[i]=0;
        }
        pvans.clear();
        pva[0]=0;
        int pvla=1,pvL=0;
        for (int i=1;i<pvN;i++){
            int pvnum=query(0,i);
            if (pvnum!=pvla){
                pva[i]=pvla;
                pvbo[pvla]=1;
                for (int u=pvla+1;u<pvnum && pvL<i-1;u++){
                    pvbo[u]=1;
                    pva[++pvL]=u;
                }
                pvL=i;
                pvla=pvnum;
            }
        }
        for (int i=0,u=1;i<pvN;i++){
            if (!pvbo[i]){
                while(pva[u]){
                    ++u;
                }
                pva[u]=i;
            }
        }
        for (int i=0;i<pvN;i++){
            pvans.push_back(pva[i]);
        }
        return pvans;
    }
    /*for (int i=0;i<n;i++){
        pva[i]=0;
        for (int u=i;u<n;u++){
            pvf[i][u]=0;
        }
    }*/
    for (int i=0;i<n;i++){
        pvf[i][i]=query(i,i);
        if (pvf[i][i]){
            pvid0=i;
            pva[i]=0;
            break;
        }
    }
    for (int i=0;i<n;i++){
        if (i!=pvid0){
            pvf[i][i]=0;
        }
        pva[i]=0;
        pvbo[i]=0;
        for (int u=i+1;u<n;u++){
            if (i<= pvid0 && pvid0 <=u){
                pvf[i][u]=query(i,u);
            }else{
                pvf[i][u]=0;
            }
        }
    }
    pvbl=0;
    pvans.clear();
    pvdfs(0);
    /*for (int i=0;i<n;i++){
        pvans.push_back(pva[i]);
    }*/
    return pvans;
}
/*
int main(){
    int n,t;
    pvTid=9;
    std::cin >> t;
    while(t--){
            cnt=0;
    std::cin >> n;
    for (int i=0;i<n;i++){
        std::cin >> a[i];
    }
    auto i=perm(n);
    for (auto u:i){
        std::cout << u << " ";
    }
    std::cout << "\n" << cnt << "\n";
    }
    return 0;
}*/

