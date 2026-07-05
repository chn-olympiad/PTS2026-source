#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
map<long long,int>m;
int testp;
int qcnt;
int len;
const int N=3e4+50;
bool fi[N];
int z_loc;
void init(int c, int t) {
    qcnt=0;
    m.clear();
    testp=c;
}
long long has(long long l,long long  r){
    return (l*1e6)+r;
}
int fin(int l,int r){
    
    if(l>r)swap(l,r);
  //  cout<<"fin"<<l<<" "<<r<<endl;
   if(m.count(has(l,r)))return m[has(l,r)];
    if(qcnt<6e5)m[has(l,r)]=query(l,r);
    else return len+1;
    qcnt++;
    return query(l,r);
}
int search_zero(int l,int r){
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(fin(l,mid)>0)return search_zero(l,mid);
    return search_zero(mid+1,r);
}

int b_s1(int l,int r,int loc,int num){
    if(l==r)return l;
    int mid=(l+r+1)>>1;
   // cout<<l<<" "<<r<<" "<<mid<<" loc="<<loc<<" "<<fin(loc,mid)<<endl;
    if(fin(loc,mid)<num)return b_s1(l,mid-1,loc,num);
    return b_s1(mid,r,loc,num);
}
int b_s2(int l,int r,int loc,int num){
    if(l==r)return l;
    int mid=(l+r)>>1;
  //  cout<<l<<" "<<r<<" "<<mid<<" loc="<<loc<<" "<<fin(loc,mid)<<endl;
    if(fin(loc,mid)>=num)return b_s2(l,mid,loc,num);
    return b_s2(mid+1,r,loc,num);
}
vector<int>ans;
int bb_s(int f_l,int f_r,int num){
  //cout<<"b_s_____"<<" "<<f_l<<" "<<f_r<<endl;
    if(fin(f_l,len-1)>=num){
        return b_s2(f_r+1,len-1,f_l,num);
    }
    return b_s1(0,f_l-1,f_r,num);
}
std::vector<int> perm(int n) {
    m.clear();
    len=n;
    qcnt=0;
    memset(fi,0,sizeof fi);
    if(testp!=9&&testp!=10){
        z_loc=search_zero(0,n-1);
    }else{
        z_loc=0;
    }
    ans.clear();
    for(int i=1;i<=n;i++)ans.push_back(-1);
    ans[z_loc]=0;
    
    //cout<<z_loc<<endl;
    
    fi[0]=1;
    int l_b=z_loc,r_b=z_loc;
    int now_num=2;
    while(l_b!=0||r_b!=len-1){
        int k=bb_s(l_b,r_b,now_num);
        l_b=min(l_b,k);
        r_b=max(r_b,k);
        int last=now_num;
        ans[k]=now_num-1;
        fi[now_num-1]=1;
      //  cout<<k<<" "<<now_num-1<<endl;
        now_num=fin(l_b,r_b)+1;
        for(int j=l_b;j<=r_b;j++){
           if(ans[j]!=-1)continue;
           if(last>=now_num-1)break;
           ans[j]=last;
           last++;
        }
    }
    int p=0;
    for(int i=0;i<n;i++){
        if(ans[i]!=-1)continue;
        while(fi[p])p++;
        ans[i]=p;
        fi[p]=1;
    }
   // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
   // cout<<endl;
    return ans;
}
/*
0 2
6
1 3 5 0 4 2
6
4 2 3 5 0 1

0 1
13
8 3 1 0 4 5 7 9 6 2 10 11 12

0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/