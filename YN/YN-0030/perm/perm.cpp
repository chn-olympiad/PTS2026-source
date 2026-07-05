/*
A：询问所有[0,R]得到答案并输出
B：二分找到0，向左右询问2n次确定所有序列
一种（n+log n )的做法是：
先二分确定0的位置，记为P，依次询问【0，P】，【0，P+1】……和【P，N-1】，【P-1，N-1】……
得到所有有用区间，最后剩下的数字填充
*/
#include <bits/stdc++.h>
#include "perm.h"
#define mid ((l+r)>>1)
using namespace std;
const int N=3e4+5;
int a[N],b[N],c[N],s[N];
void init(int c, int t){return ;}
std::vector<int> perm(int n) {

    vector<int>q;
    q.clear();
    memset(a,0,sizeof(a));//原始数据
    memset(c,0,sizeof(c));//标记
    memset(b,0,sizeof(b));//结果
    memset(s,0,sizeof(s));//位置
    int l=0,r=n-1,zero,pt=1;
    while(r>mid){
        zero=query(l,mid);
        if(zero) r=mid;
        else l=mid+1;
    }
    zero=mid;
  //  q.push_back(zero);
        l=query(zero,n-1);
        r=query(0,zero);
    if(zero!=0){
        for(int i=0;i<zero;i++) a[i]=query(i,n-1);
        a[zero]=l;
        for(int i=0;i<=zero;i++){
            if(i==0) continue;
            if(c[a[i]]) continue;
            c[a[i]]=1;
            b[i-1]=a[i];
        }
    }
    if(zero!=n-1){
        for(int i=n-1;i>zero;i--) a[i]=query(0,i);
        a[zero]=r;
        for(int i=n-1;i>=zero;i--){
            if(i==n-1) continue;
            if(c[a[i]]) continue;
            c[a[i]]=1;
            b[i+1]=a[i];
        }
    }
    for(int i=0;i<n;i++){
        if(i==zero){
                s[zero]=i;
            continue;
        }
        if(b[i]){
            s[b[i]]=i;
            continue;
        }
    }
    int last=0;
    for(int i=1;i<n;i++){
        if(c[i]){
              //  q.push_back(100+i);
                int si=s[i],ch;//si 位置
        if(si>zero) ch=-1; else ch=1;
            for(int j=i;j>last;j--){// j是数字
                if(c[j]) continue;//得到可用数字
                while(si==zero||b[si]) si+=ch; //可用位置
                c[j]=1;
                b[si]=j;
                s[j]=si;
      //  cout<<j<<"?"<<si<<" ";
            }
                last=i;
        }
    }
  //  q.push_back(last);
    for(int i=0;i<n;i++){
        if(i==zero){
            q.push_back(0);
            continue;
        }
        if(b[i]){
            q.push_back(b[i]);
            continue;
        }
        while(c[last]) last++;
        b[i]=last;
        c[last]=1;
        q.push_back(b[i]);

    }
  //  for(int i=0;i<n;i++) q.push_back(b[i]);
    return q;
}
                /*
int main(){
    vector<int>p;
    p=perm(3);
    for(auto o:p){ cout<<o<<" ";}
    p=perm(5);
    for(auto o:p){ cout<<o<<" ";}
    return  0;
}
                */
