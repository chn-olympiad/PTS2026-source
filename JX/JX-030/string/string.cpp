#include<bits/stdc++.h>
using namespace std;
const int N=210;
int n,k;
int a[2060][2060],top[2060],cnt[2060];
string s,x;
bool fff=0;
bool check(string &a,int l,int len){
    int j=1;
    //cout<<a<<"asd"<<'\n';
    for(int i=l;i<=l+len-1;i++){
        if(a[i]<s[j])return true;
        else if(a[i]>s[j])return false;
        j++;
        if(j>n)return false;
    }
    if(len<n)return true;
    else return false;    
}
bool check_all(){
    int cc=0;
    for(int len=1;len<=n;len++){
        for(int l=1;l+len-1<=n;l++){
            if(l+len-1>n)continue;
            //cout<<x;
            if(check(x,l,len))cc++;
        }
    }
    //cout<<cc<<'\n';
    if(cc==k){
        //cout<<x<<'\n';
        return true;
    }
    return false;
}
void dfs(int i,int len){
    if(fff==1)return ;
    if(i>=len+1){
        if(check_all())fff=1;
        return ;
    }
    if(x[i]=='0'||x[i]=='1')dfs(i+1,len);
    else{
        x[i]='1';
        //cout<<x<<'\n';
        dfs(i+1,len);
        x[i]='0';
        dfs(i+1,len);
        x[i]=' ';
    }
    return ;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c,T;
    cin>>c>>T;
    if(c>=1&&c<=3){
        while(T--){
            cin>>n>>k>>s;
            int cc=0;
            fff=0;
            s=' '+s;
            for(int len=1;len<=n;len++){
                for(int l=1;l+len-1<=n;l++){
                    if(l+len-1>n)continue;
                    if(check(s,l,len))cc++;
                }
            }
            if(cc>k){
                cout<<"Impossible"<<'\n';
                continue;
            }
            x.clear();
            for(int len=n+1;len<=15;len++){
                for(int l=1;l<=len-n+1;l++){
                    for(int j=1;j<=n;j++){
                        x[j+l-1]=s[j];
                        //cout<<j+l-1<<" "<<x[j+l-1]<<'\n';
                    }
                    dfs(1,len);
                    x.clear();
                    if(fff==1)break;
                }
                if(fff==1)break;
                
            }
            if(fff==1)continue;
            cout<<"Impossible"<<'\n';
        }
    }
    if(c>=4&&c<=6){
        while(T--){
            cin>>n>>k>>s;
            int sum=(2+n)*(n-1)/2;
            if(sum>k){
                cout<<"Impossible"<<'\n';
                continue;
            }
            for(int i=1;i<=k+10;i++){
                for(int j=1;j<=k+10;j++){
                    a[i][j]=0;
                }
            }
            int b=0;
            for(int i=1;i<=k+10;i++){
                top[i]=0;
                cnt[i]=1e9;
            }
            for(int i=1;i<n;i++){
                b+=i;
                top[b]=1;
                cnt[b]=i+1;
                a[b][top[b]]=i;
            }
            for(int i=1;b<=k;i++){
                b+=n-1;
                top[b]=1;
                cnt[b]=n+i;
                a[b][top[b]]=n+i-1;
            }
            for(int i=1;i<=k+10;i++){
                for(int j=1;j<i;j++){
                    if(cnt[i]>cnt[i-j]+cnt[j]){
                        top[i]=0;
                        cnt[i]=cnt[i-j]+cnt[j];
                        for(int l=1;l<=top[i-j];l++){
                        a[i][++top[i]]=a[i-j][l];
                        }
                        for(int l=1;l<=top[j];l++){
                            a[i][++top[i]]=a[j][l];
                        }
                    }
                }
            }
            for(int i=1;i<=top[k];i++){
                if(i!=1)cout<<1;
                for(int j=1;j<=a[k][i];j++){
                    cout<<0;
                }
            }
            cout<<'\n';
        }
    }
    if(c>=7&&c<=9){
        while(T--){
            cin>>n>>k>>s;
            int sum=(2+n)*(n-1)/2;
            if(sum>k){
                cout<<"Impossible"<<'\n';
                continue;
            }
            
        }
    }
    return 0;
}