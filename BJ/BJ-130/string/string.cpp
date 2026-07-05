#include<iostream>
#include<cstdio>
using namespace std;
const int N=205;

int C,T;
int n,k;
string str;

bool cmp(string str1,string str2){
    for(int i=0;i<min(str1.length(),str2.length());i++){
        if(str1[i]<str2[i])return true;
        if(str1[i]>str2[i])return false;
    }
    return str1.length()<str2.length();
}

bool ok(string str1,string str2){
    int len1=str1.length(),len2=str2.length();
    bool flag=false;
    for(int i=0;i+len1-1<len2;i++){
        if(str1==str2.substr(i,len1)){
            flag=true;
        }
    }
    if(flag==false)return false;
    int cnt=0;
    for(int l=0;l<len2;l++){
        string tmp;
        for(int r=l;r<len2;r++){
            tmp+=str2[r];
            if(cmp(tmp,str1))cnt++;
        }
    }
    return cnt==k;
}

void solve(){
    cin>>n>>k;
    cin>>str;
    if(C<=3){
        for(int len=1;len<=15;len++){
            for(int i=0;i<1<<len;i++){
                string str2;
                for(int j=0;j<len;j++){
                    if(i&1<<j)str2+="1";
                    else str2+="0";
                }
                if(ok(str,str2)){
                    cout<<str2<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
    }else if(C<=6){
        int m=(k+(n-1)*(n-2)/2)/(n-1);
        int cnt=k-(m*(n-1)-(n-1)*(n-2)/2);
        if(m<n){
            cout<<"Impossible\n";
        }else{
            for(int i=1;i<=m;i++){
                cout<<0;
            }
            for(int i=10;i>=1;i--){
                if(cnt>=i*(i+1)/2){
                    cout<<1;
                    for(int j=1;j<=i;j++){
                        cout<<0;
                    }
                    cnt-=i*(i+1)/2;
                }
            }
            cout<<'\n';
        }
    }
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin>>C>>T;
    while(T--){
        solve();
    }
    return 0;
}