#include<bits/stdc++.h>
#define mk make_pair
using namespace std;
const int M=3005;
int n,k,_,T;
char s[M];
bool check(vector<int>vt){
    reverse(vt.begin(),vt.end());
    int m=vt.size();
    for(int i=0,fl;i+n<=m;i++){
        fl=1;
        for(int j=1;j<=n;j++){
            if(vt[i+j-1]!=s[j]-'0'){fl=0;break;}
        }
        if(fl)return 1;
    }
    return 0;
}
pair<vector<int>,bool>dfs(int x,int lim,int sum,vector<int>vt){
    if(sum>k)return mk(vt,0);
    if(x>lim){
        if(sum==k&&check(vt))return mk(vt,1);
        return mk(vt,0);
    }
    int val=0;
    vt.emplace_back(0);
    for(int i=vt.size()-1,j=1;i>=0&&j<=n;i--,j++){
        if(vt[i]>s[j]-'0')break;
        if(vt[i]<s[j]-'0'){val+=i+1;break;}
        if(j<n)val++;
    }
    auto ans=dfs(x+1,lim,sum+val,vt);
    if(ans.second)return ans;
    vt.pop_back();
    vt.emplace_back(1);
    val=0;
    for(int i=vt.size()-1,j=1;i>=0&&j<=n;i--,j++){
        if(vt[i]>s[j]-'0')break;
        if(vt[i]<s[j]-'0'){val+=i+1;break;}
        if(j<n)val++;
    }
    return dfs(x+1,lim,sum+val,vt);
}
void sol1(){
    cin>>n>>k>>s+1;
    // cout<<s+1<<"\n";
    for(int i=n;i<=15;i++){
        auto ans=dfs(1,i,0,{});
        if(ans.second){
            // cout<<"#!";
            for(int i=ans.first.size()-1;i>=0;i--)cout<<ans.first[i];
            cout<<"\n";
            break;
        }
        if(i==15){
            cout<<"Impossible\n";
        }
    }
}
void sol2(){
    cin>>n>>k>>s+1;
    int sum=(1+n)*n/2-1;
    if(sum>k){
        cout<<"Impossible\n";
        return ;
    }
    vector<int>ans={};
    int cnt=n;k-=sum;
    for(int i=1;i<=n;i++)ans.emplace_back(0);
    while(k){
        if(k<=90){
            vector<int>tmp=ans;
            reverse(tmp.begin(),tmp.end());
            // for(int x:ans)cout<<x;
            // cout<<"\n";
            for(int i=1;i<=20;i++){
                auto val=dfs(1,i,0,tmp);
                if(val.second){
                    // cout<<"#!";
                    reverse(val.first.begin(),val.first.end());
                    for(int x:val.first)cout<<x;
                    cout<<"\n";
                    return;
                }
            }
        }
        if(min(cnt+1,n-1)<=k){
            k-=min(cnt+1,n-1);
            cnt++;
            ans.emplace_back(0);
        }
        // else{
        //     for(int i=1;i<=15;i++){
        //         auto val=dfs(1,i,)
        //     }
        //     // cnt=0;
        //     // ans.emplace_back(1);
        // }
    }
    // assert(0);
    // for(auto x:ans)cout<<x;
    // cout<<"\n";
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>_>>T;
    while(T--){
        if(_<=3)sol1();
        if(_>=4)sol2();
    }
    return 0;
}