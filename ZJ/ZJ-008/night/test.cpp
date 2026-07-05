#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

int n=10;

set<vector<pii>> s;

void dfs(vector<pii> a){
    if(s.count(a))return;
    s.insert(a);
    if(a.size()==1)return;
    vector<pii> b=a;
    pii x=b.back(); b.pop_back();
    pii y=b.back(); b.pop_back();
    b.insert(b.begin(),pii(y.first,x.second));
    dfs(b);
    b=a;
    x=b.front(); b.erase(b.begin());
    y=b.front(); b.erase(b.begin());
    b.push_back(pii(x.first,y.second));
    dfs(b);
}

int main(){
    vector<pii> a;
    for(int i=0;i<n;i++)a.emplace_back(i,i);
    dfs(a);
    for(auto v:s){
        if(v.size()!=7)continue;
        for(auto[l,r]:v)printf("[%d,%d]",l,r);
        puts("");
    }
    return 0;
}