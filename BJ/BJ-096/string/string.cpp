//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
int t,n,k,flag,p,sum;
string s,ans,tmp;
int get_k(int n){
    for(int i=1;i<=n+10;i++){
        if((i*(i+1)>>1)>n)return i-1;
    }
    return -1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>t>>t;
    while(t--){
        cin>>n>>k>>s;
        if(s=="0"){
            cout<<"Impossible\n";
            continue;
        }
        flag=sum=0;
        for(auto x:s)if(x=='1')flag++;
        tmp=s;
        ans="";
        if(!flag){
            sum=(n+1)*n>>1;
            sum--;
            if(sum==k){
                cout<<tmp<<'\n';
                continue;
            }
            if(sum>k){
                cout<<"Impossible\n";
                continue;
            }
            k-=sum;
            p=n-1;
            for(int i=1;i<=k/p;i++)ans='0'+ans;
            k%=p;
            while(k){
                sum=get_k(k);
                k-=sum*(sum+1)>>1;
                ans='1'+ans;
                while(sum--)ans='0'+ans;
            }
            cout<<ans<<tmp<<'\n';
            continue;
        }
        s=' '+s;
        for(int i=1;i<=n;i++){
            p=i;
            flag=1;
            for(int j=1;p<=n;j++,p++){
                if(j==n)break;
                if(s[j]>s[p])flag=0;
                if(flag&&s[j]<s[p])break;
                sum++;
            }
        }
        if(sum==k){
            cout<<tmp<<'\n';
            continue;
        }
        if(sum>k){
            cout<<"Impossible\n";
            continue;
        }
        k-=sum;
        flag=0;
        for(auto x:s)if(x=='0')flag++;
        p=get_k(k);
        if(!flag){
            if(p*(p+1)>>1==k){
                cout<<tmp;
                for(int i=1;i<=p;i++)cout<<0;
                cout<<'\n';
                continue;
            }
            for(int i=1;i<=p;i++)ans='0'+ans;
        }
        cout<<"Impossible\n";
    }
    return 0;
}