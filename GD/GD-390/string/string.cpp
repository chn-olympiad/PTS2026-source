#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
int c,t;
int n,k,x,y,h;
string str;
int a[N],b[N];
bool chk1() {
    if(h<n) return false;
    for(int i=1;i<=h-n+1;i++) {
        bool fl=1;
        for(int j=i;j<=i+n-1;j++) {
            if(a[j-i+1]!=b[j]) {
                fl=0;
                break;
            }
        } 
        if(fl) return 1;
    }
    return 0;
}
bool chk2() {
    if(h<n) return false;
    int cnt=0;
    for(int i=1;i<=h;i++) {
        bool fl=1;int j;
        for(j=i;j<=min(i+n-1,h);j++) {
            if(a[j-i+1]!=b[j]) {
                fl=0;
                break;
            } else cnt+=(j!=i+n-1);
        }
        if(!fl&&a[j-i+1]>b[j]) {
            cnt+=h-j+1;
        }
    }
    return cnt==k;
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--) {
        cin>>n>>k;
        cin>>str;
        for(int i=0;i<n;i++) a[i+1]=str[i]-'0';
        for(int i=2;i<(1<<16);i++) {
            for(int j=1;j<=16;j++) {
                b[j]=(bool)(i&(1<<(j-1)));
                if(i&(1<<(j-1))) h=j;
            }
            h--;
            if(chk1()&&chk2()) {
                for(int j=1;j<=h;j++) cout<<b[j];
                cout<<endl;
                break;
            }
        }
        if(!chk1()||!chk2()) cout<<"Impossible"<<endl;
    }
    return 0;
}