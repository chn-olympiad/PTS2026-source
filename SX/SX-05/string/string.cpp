#include<bits/stdc++.h>
using namespace std;
const int N=5050,M=998244353;
#define int long long
int n,k,c,T;
string s;
int check(string a,string b){
    int k=0,ck=0;
    for(int i=0;i+a.size()<=b.size();i++){
        bool f=1;
        for(int j=0;j<a.size();j++){
            if(a[j]!=b[i+j]){f=0;break;}
        }
        if(f){ck=1;break;}
    }
    if(!ck)return 0;
    for(int i=0;i<b.size();i++){
        int f=0;
        for(int j=i;j<b.size();j++){
            if(j-i<a.size() and !f){
                if(b[j]>a[j-i])break;
                else if(b[j]<a[j-i])k++,f=1;
                else if(j-i==a.size()-1)break;
                else k++;
            }else k++;
        }
    }
    return k;
}

void solve(){
    cin>>n>>k>>s;
    if(n==1 and s=="0"){
        cout<<"Impossible\n";
        return ;
    }
    if(c<=3){
        for(int len=n;len<=15;len++){
            for(int i=0;i<(1<<len);i++){
                string t="";
                for(int j=0;j<len;j++)t+=char('0'+((i>>j)&1));
                if(check(s,t)==k){
                    cout<<t<<'\n';
                    return ;
                }
            }
        }
        cout<<"Impossible\n";
        return ;        
    }
    if(c==4 or c==5 or c==6){
        k-=n*(n+1)/2-1;
        if(k<0){
            cout<<"Impossible\n";
            return ;
        }
        vector<int>ans;
        int num=n;
        while(k>=n-1){
            k-=n-1;
            num++;
        }
        ans.push_back(num);
        while(k){
            num=0;
            while(k>=num+1){
                k-=num+1;
                num++;
            }
            ans.push_back(num);
        }
        for(int i=0;i<ans.size();i++){
            for(int j=1;j<=ans[i];j++)cout<<'0';
            if(i!=ans.size()-1)cout<<'1';
        }
        cout<<'\n';
    }
    for(int len=n;len<=15;len++){
        for(int i=0;i<(1<<len);i++){
            string t="";
            for(int j=0;j<len;j++)t+=char('0'+((i>>j)&1));
            if(check(s,t)==k){
                cout<<t<<'\n';
                return ;
            }
        }
    }
    cout<<"Impossible\n";
    // if(c==7 or c==8 or c==9){
    //     int rk=k,a1=0,a0=1e9,ll=0;
    //     k-=n*(n+1)/2-1;
    //     if(k<0){
    //         cout<<"Impossible\n";
    //         return ;
    //     }      
    // }

}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--)solve();
    return 0;
}