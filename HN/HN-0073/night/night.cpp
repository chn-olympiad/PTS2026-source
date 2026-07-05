#include<bits/stdc++.h>
using namespace std;
int c,t;
int a[300],b[300];
int la[300];
int n,m;
int l,r;
bool f(int l,int r,int L,int R){
    return 1;
}
void work(){

        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        int sum=0;
        for(int j=1;j<=m;j++){
            cin>>b[j];
    sum^=b[j];
        }
        for(int i=1;i<=n;i++){
            la[i]=la[i-1]^a[i];
        }la[n+1]=0;
        if(sum!=la[n]){
            cout<<"No\n";
        }else{
            l=0,r=n+1;
            if(n==m){
                bool xx=0;
                for(int i=1;i<=n;i++){
                    if(a[i]!=b[i])xx=1;
                }if(xx){
                    cout<<"No\n";
                }else{
                    cout<<"Yes\n\n";
                }
            }else{
                //le->ri
                l=2;
                sum=la[2];
                while(r-l>=m){

                    for(int i=1;i<=m;i++){
                        if(b[i]==sum){
                            bool xx=0;
                            for(int j=i-1;j>1;j--){
                                if(b[j]!=a[r-(i-j)]){
                                    xx=1;
                                    break;
                                }
                            }if(xx)continue;
                            if(i!=1){
                                int su=1;
                                while(l-r-su+1>=m){
                                    if(b[1]==(la[r-i+1-su]^la[r-i+1])){
                                        if(f(l+1,r-i+1-su,i+1,m)){
                                            cout<<"Yes\n";
                                            for(int i=n-m;i>=1;i--){
                                                cout<<"1 ";
                                            }
                                        }
                                    }
                                }
                            }if(f(l+1,r-1,2,m)){
                                cout<<"Yes\n";
                                for(int i=n-m;i>=1;i--){
                                    cout<<"1 ";
                                }
                            }
                        }
                    }

                    if(n+1-r<l-1){
                        r=r-1;
                        sum^=a[r];
                    }else{
                        l=l+1;
                        sum^=a[l];
                    }
                }
            }
        }
        
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        work();
    }
    return 0;
}
//Win@2026SX_Day1#AK!