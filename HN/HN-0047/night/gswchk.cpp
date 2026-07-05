#include <bits/stdc++.h>
using namespace std;

ifstream fin1("night.in");
ifstream fin2("night.out");
ifstream fin3("night4.ans");

int n,m,a[100000],b[1000000];
int main(){
    int tid,T;
    fin1>>tid>>T;
    while(T--){
        fin1>>n>>m;
        for(int i=1;i<=n;i++) fin1>>a[i];
        for(int i=1;i<=m;i++) fin1>>b[i];
        string s2,s3;
        fin2>>s2,fin3>>s3;
        if(s2!=s3){
            cout<<"WA!\n";
            exit(0);
        }
        if(s2=="Yes"){
            for(int i=1;i<=n-m;i++) fin2>>a[i];
            for(int i=1;i<=n-m;i++) fin3>>a[i];
        }
    }
    cout<<"AC!\n";

}