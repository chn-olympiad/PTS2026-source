#include <bits/stdc++.h>

using namespace std;
using ll=long long;

//in out ans

const int kMaxN=3100;

string x,y,s;

int c,t,n,k;

int main(int argc, char* argv[]) {
    ifstream fin(argv[1]);
    ifstream fin1(argv[2]);
    ifstream fin2(argv[3]);
fin>>c>>t;
for(int i=1;i<=t;i++){
fin1>>x,fin2>>y;fin>>n>>k>>s;
if((x=="Impossible")!=(y=="Impossible")){
    cout<<"WA"<<x<<y;break;
}
if(x!="Impossible"&&y!="Impossible"){bool f=0;
for(int i=0;i+n-1<x.size();i++){
    if(x.substr(i,n)==s){
        f=1;break;
    }
}if(!f){
    cout<<"WA not have S";break;
}int cnt=0;
for(int i=0;i<x.size();i++){
    for(int j=1;i+j-1<x.size();j++){
        cnt+=x.substr(i,j)<s;
    }
}if(cnt!=k){
    cout<<"WA cnt!=k"<<cnt<<' '<<k;break;
}if(x.size()>y.size()){
    cout<<"WA not min length"<<x.size()<<' '<<y.size();break;
}cout<<x.size()<<' '<<y.size()<<'\n';
}
}cout<<"All corect";
  return 0;
}