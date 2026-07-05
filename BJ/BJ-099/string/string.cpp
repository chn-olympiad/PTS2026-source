#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;

int CASE,T;
int n,k;
char s[210];

bool check(char ns[],int l,int r){
    if(r-l+1>=n){
        for(int i=0;i<n;i++){
            if(ns[i+l]<s[i]){
                return 1;
            }
            else if(ns[i+l]>s[i]){
                return 0;
            }
        }
        return 0;
    }
    else{
        for(int i=0;i<=r-l;i++){
            if(ns[i+l]<s[i]){
                return 1;
            }
            else if(ns[i+l]>s[i]){
                return 0;
            }
        }
        return 1;
    }
}

int get(vector<int> v){
    int res=0;
    for(int t:v){
        res+=t;
        res++;
    }
    res--;
    return res;
}

vector<int> dfs(vector<int> v,int now){
    if(now==0){
        return v;
    }
    vector<int> res;
    int tot;
    for(int i=v[v.size()-1];i>=1;i--){
        int x;
        if(i>=n){
            x=(n-1)*i-(n-2)*(n-1)/2;
        }
        else{
            x=i*(i+1)/2;
        }
        if(x<=now){
            if(!res.size()){
                v.push_back(i);
                res=dfs(v,now-x);
                v.pop_back();
                tot=get(res);
            }
            else{
                vector<int> y=dfs(v,now-x);
                int z=get(y);
                if(z<tot){
                    res=y;
                }
            }
        }
    }
    return res;
}

signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>CASE>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        bool flg=1;
        for(int i=0;i<n;i++){
            if(s[i]=='1'){
                flg=0;
                break;
            }
        }
        if(flg){
            if(n==1){
                if(k!=0){
                    cout<<"Impossible\n";
                }
                else{
                    cout<<"0\n";
                }
                continue;
            }
            int l=(k+(n-2)*(n-1)/2)/(n-1);
            if(l<n){
                cout<<"Impossible\n";
                continue;
            }
            int now=(n-1)*l-(n-2)*(n-1)/2;
            if(k==now){
                for(int i=1;i<=l;i++){
                    cout<<'0';
                }
                cout<<'\n';
                continue;
            }
            vector<int> ans;
            int tot=0;
            for(int i=n;i<=l;i++){
                vector<int> v;
                v.push_back(i);
                v=dfs(v,(n-1)*i-(n-2)*(n-1)/2);
                if(!ans.size()){
                    ans=v;
                    tot=get(ans);
                }
                else if(get(v)<tot){
                    ans=v;
                    tot=get(ans);
                }
            }
            for(int i=0;i<ans.size()-1;i++){
                for(int j=1;j<=ans[i];j++){
                    cout<<'0';
                }
                cout<<'1';
            }
            for(int j=1;j<=ans[ans.size()-1];j++){
                cout<<'0';
            }
            cout<<'\n';
        }
        else if(n<=20){
            char ns[100];
            bool fflag=1;
            for(int t=n;t<=20;t++){
                bool hve=0;
                for(int i=0;i<(1<<t);i++){
                    for(int j=0;j<t;j++){
                        if(i&(1<<j)){
                            ns[j]='1';
                        }
                        else{
                            ns[j]='0';
                        }
                    }
                    int tot=0;
                    bool ffflag=1;
                    for(int l=0;l<=t-n;l++){
                        bool flag=1;
                        for(int w=0;w<n;w++){
                            if(s[w]!=ns[w+l]){
                                flag=0;
                                break;
                            }
                        }
                        if(flag){
                            ffflag=0;
                            break;
                        }
                    }
                    if(ffflag){
                        continue;
                    }
                    for(int l=0;l<t;l++){
                        for(int r=l;r<t;r++){
                            if(check(ns,l,r)){
                                tot++;
                            }
                        }
                    }
                    if(tot==k){
                        hve=1;
                        fflag=0;
                        for(int w=0;w<t;w++){
                            cout<<ns[w];
                        }
                        cout<<'\n';
                        break;
                    }
                }
                if(hve){
                    break;
                }
            }
            if(fflag){
                cout<<"Impossible\n";
            }
        }
        else{
            cout<<"Impossible\n";
        }
    }

    return 0;
}







//-fsanitize=undefined,leak,address -g -Wall -Wextra -Wshadow -Wconversion
//ulimit -v(memory) -s(stack)
//time ./a < a.in
// /usr/bin/time ./a < a.in
