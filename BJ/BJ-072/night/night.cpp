#include<iostream>
#include<vector>
using namespace std;
const int MAXN=260;
int a[MAXN],b[MAXN],n,m;
int suma[MAXN],sumb[MAXN];
bool Check(){
    for(int i=1;i<=n;i++){
        suma[i]=suma[i-1]^a[i];
    }
    return suma[n]==b[1];
}
int opt[MAXN];
bool Dfs(vector<int> &v){
    if(v.size()==m){
        for(int i=1;i<=m;i++){
            if(v[i-1]!=b[i]){
                return false;
            }
        }
        return true;
    }
    vector<int> v1,v2;
    int sz=v.size(),fir1=v[0],fir2=v[1],lst1=v[sz-1],lst2=v[sz-2];
    v2.push_back(lst1^lst2);
    for(int i=2;i<sz;i++){
        v1.push_back(v[i]);
    }
    for(int i=0;i<sz-2;i++){
        v2.push_back(v[i]);
    }
    v1.push_back(fir1^fir2);
    opt[v.size()]=1;
    if(Dfs(v1)){
        return true;
    }
    opt[v.size()]=2;
    if(Dfs(v2)){
        return true;
    }
    return false;
}
void Work1(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    vector<int> v;
    for(int i=1;i<=n;i++){
        v.push_back(a[i]);
    }
    if(Dfs(v)){
        cout<<"Yes"<<endl;
        for(int i=n;i>m;i--){
            cout<<opt[i]<<" ";
        }
        cout<<endl;
    }
    else{
        cout<<"No"<<endl;
    }    
}
void Work3(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    if(Check()){
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++){
            cout<<"1 ";
        }
        cout<<endl;
    }
    else{
        cout<<"No"<<endl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        if(c>=0&&c<=1){
            Work1();
        }
        else if(c==3){
            Work3();
        }
        else{
            Work1();
        }
    }
    return 0;
}