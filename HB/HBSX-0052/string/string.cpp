#include<bits/stdc++.h>
using namespace std;

bool flag = 0;
string now;
string s;
int num[55];
int n,k;
void dfs(int step,int len){
    if(flag)return;
    if(len==step-1){
        int cnt = 0;
        bool t = 0;
        for(int i = 0;i<=len-n;i++){
            if(now.substr(i,n)==s)t = 1;
        }
        if(!t)return;
        int p = 0;
        for(int l = 1;l<=len;l++){
            for(int r = l;r<=len;r++){
                string tmp = now.substr(l-1,r-l+1);
                if(tmp<s)cnt++;
            }
        }
        if(cnt==k){
            cout<<now<<"\n";
            flag = 1;
        }
        return;
    }
    string y = now;
    now+="1";
    dfs(step+1,len);
    now = y;
    now+="0";
    dfs(step+1,len);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        flag = 0;
        cin>>s;
        if(c==4||c==5||c==6){
            for(int i = 1;i<=n;i++)num[i] = i*(i+1)/2;
            for(int i = n;i>=1;i--){
                while(k>=num[i]){
                        k-=num[i];
                        for(int j = 1;j<=i;j++)cout<<0;
                if(k!=0)cout<<1;
                }
            }
            cout<<endl;
            continue;
        }
        for(int len = n;len<=15;len++){
            now = "";
            dfs(1,len);
            if(flag)break;
        }
        if(!flag)cout<<"Impossible\n";
    }
    return 0;
}
