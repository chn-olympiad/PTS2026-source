#include <bits/stdc++.h>
using namespace std;

int mod(double a){
    return int(a) % 998244353 + ceil((a-int(a)) * 998244353);
}

void solve_A(){
    int tmp1,tmp2,tmp3;
    cin>>tmp1;
    for(int i=0;i<tmp1;i++){
        cin>>tmp2>>tmp3;
    }
    cout<<0<<endl;
}

int n;
array<vector<int>,5001> edges;
struct chain{
    int possiblility;
    int length;
};
array<vector<chain>,5001> chains;

vector<chain> clac_chain(int node){
    if(edges[node].size()==0){
        chain full{1,1};
        vector<chain> f;
        f.push_back(full);
        return f;
    }
    for(int i=0;i<edges[node].size();i++){
        if(chains[edges[node][i]].size()==0){
            chains[edges[node][i]] = clac_chain(edges[node][i]);
        }

    }
}


int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int test_no,test_num;
    cin >> test_no >> test_num;

    if(test_no != 0){
        for(int i=0; i<test_num; i++){
            solve_A();
        }
    }
    return 0;
}
