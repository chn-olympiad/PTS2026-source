#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,k;
string s;
int pla[2005];
int nx[2005];
int str[20];
bool f=false;
void dfs(int lev,int e){
    if(f){
        return;
    }
    else if(e>lev){
            /*for(int i=1;i<=lev;i++){
                cout<<str[i];
            }
            cout<<endl;*/
        int nk=0;
        for(int l=1;l<=lev;l++){
            for(int r=l;r<=lev;r++){
                bool i=true;
                int cnt=0;
                for(int x=l;(x<=r&&cnt<n);x++){
                    if(str[x]>s[cnt]){
                        i=false;
                        break;
                    }
                    cnt++;
                }
                if(i){
                    nk++;
                }
            }
        }
    //cout<<"nk:"<<nk<<" "<<k<<endl;
        if(nk==k){
            f=true;
            for(int i=1;i<=lev;i++){
                cout<<str[i];
            }
            cout<<endl;
            return;
        }
    }
    str[e]=0;
    dfs(lev,e+1);
    str[e]=1;
    dfs(lev,e+1);
    return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    for(int i=1;i<=2000;i++){
        pla[i]=pla[i-1]+i;
    }
    while(t--){
        if(c==4||c==5||c==6){
            cin>>n>>k>>s;
            //cout<<pla[n]<<endl;
            if(pla[n]-1>k||n==1&&k!=0){
                cout<<"Impossible"<<endl;
            }
            else if(pla[n]-1==k){
                cout<<s<<endl;
            }
            else{
                int ans=0;
                for(int x=1;x<=2000;x++){
                    if(x<n){
                        nx[x]=pla[x];
                    }
                    else{
                        nx[x]=(n-1)*x-pla[n-2];
                    }
                    //cout<<x<<":"<<nx[x]<<" ";
                }
                //cout<<endl;
                int lg=k/n;
                while(nx[lg]<k){
                    lg++;
                }
                int len=INT_MAX;
                for(int l=lg;l>=k/n;l--){
                    if(nx[l]>k){
                        continue;
                    }
                    int left=k,nlen=0;
                    for(int x=l;x>=1;x--){
                        while(nx[x]<=left){
                            //cout<<nx[x]<<" ";
                            left-=nx[x];
                            nlen+=x+1;
                            //cout<<x<<" ";
                        }
                    }
                    nlen-=1;
                    //cout<<"nlen"<<nlen<<endl;
                    if(len>nlen){
                        len=nlen;
                        ans=l;
                    }
                }
                //cout<<"ans"<<ans<<endl;
                int nleft=k;
                for(int x=ans;x>=1;x--){
                    while(nx[x]<=nleft){
                        nleft-=nx[x];
                        for(int i=1;i<=x;i++){
                            cout<<"0";
                        }
                        if(nleft!=0){
                            cout<<"1";
                        }
                    }
                }
                cout<<endl;
            }
        }
        else{
            cin>>n>>k>>s;
            f=false;
            int st=0;
            while(pla[st]<k){
                st++;
            }
            for(int i=st;i<=15;i++){
                dfs(i,1);
                if(f){
                    break;
                }
            }
        }
    }
    return 0;
}
