#include<bits/stdc++.h>
using namespace std;

int c,t;
int n,k;
string s;
const int sum[]={0,1,3,6,10,15,21,28,36,45,55,66,78,91,105,120,136,153,171,190,210,231,253,276,300,325,351,378,406,435,465,496,528,561,595,630,666,703,741,780,820,861,903,946,990,1035,1081,1128,1176,1225,1275,1326,1378,1431,1485,1540,1596,1653,1711,1770,1830,1891,1953,2016,2080,2145,2211,2278,2346,2415,2485,2556,2628,2701,2775,2850,2926,3003,3081,3160,3240};
int ans[3005];
// int dfs(int st,int len,int maxl){//
//     //cmp
//     for(int i=0;i<n;i++){
//         if(s[i]-'0')
//     }
// }
// void solveA(){
//     cin>>n>>k;
//     cin>>s;

// }
vector<int> ans0;
int ansn;
int res;
bool dfs1(int t,int ansn){//depth,curr_ans,
    // cerr<<t<<" \n";
    // cerr<<ans0[t]<<"\n";
    if(ansn==k){
        // res=min(ansn,res);
        return 1;
    }
    if(ansn>k)return 0;
    int tmp=n-1;
    while(ansn+sum[tmp]>k){
        tmp--;
    }
    ansn+=sum[tmp];
    int tmp1=(k-ansn)/(n-1);
    // cerr<<tmp<<" "<<tmp1<<"\n";
    ansn+=tmp1*(n-1);
    ans0[t]=tmp+tmp1;
    // if(ansn==k)return 1;
    if(ansn==k){
        // res=min(ansn,res);
        return 1;
    }
    // ans0.push_back(0);
    while(tmp1>0){
        ans0.push_back(0);
        // cerr<<ansn<<" ";
        if(dfs1(t+1,ansn))return 1;
        ans0.pop_back();
        // dfs1(t+1,ansn);
        tmp1--;
        ansn-=n-1;
        ans0[t]--;
    }
    // cerr<<"\n";
    while(tmp>0){
        ans0.push_back(0);
        // cerr<<ansn<<" ";
        if(dfs1(t+1,ansn))return 1;
        ans0.pop_back();
        // dfs1(t+1,ansn);
        tmp--;
        ansn-=(sum[tmp+1]-sum[tmp]);
        ans0[t]--;
    }
    // ans0.pop_back();
    return 0;
}
void solveB(){
    cin>>n>>k;
    cin>>s;
    if(n==1){
        cout<<"Impossible\n";
        return ;
    }
    if(sum[n-1]>k){
        cout<<"Impossible\n";
        return ;
    }
    ans0.push_back(0);
    if(dfs1(0,0)){
        int l=ans0.size();
        for(int i=0;i<l;i++){
            int cnt1=ans0[i];
            // cout<<i<<"|"<<cnt1<<" ";
            if(i && cnt1)cout<<1;
            for(int j=1;j<=cnt1;j++)cout<<0;
        }
        cout<<"\n";
    }else{
        cout<<"Impossible\n";
    }
    ans0.pop_back();
    return ;
    
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        // if(1<=c&&c<=3){
        //     solveA();
        // }
        //4~6 specB
        if(4<=c&&c<=6){
            solveB();
        }
        //i can't do it
        else cout<<"Impossible\n";
    }
    return 0;
}
//afo
//it false
//luogu:cunmin111 630366
//only feels like nothing could be better
//when i with you
//when i with you
//dancing all night
//pray we hou mian wang le
//it's break through
//it's break through