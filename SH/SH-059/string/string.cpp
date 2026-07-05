#include<iostream>
#include<cstdio>
#include<cstring>
std::string s;
void quick(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
}
int c;
int n,k;
void solve(){
    std::cin>>n>>k;
    std::cin>>s;
    if(c>=4&&c<=6){
        if(k==n-1)std::cout<<s<<"\n";
        else std::cout<<"Impossible\n";
        return;
    }
}
int main(){
    quick();
    int _;
    std::cin>>c>>_;
    while(_--)solve();
    return 0;
}