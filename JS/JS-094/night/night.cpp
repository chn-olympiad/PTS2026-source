#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255],sum[255][255];
int s(int pos,int l,int r){//0 shun 1 ni
    if ((l>r)==pos) return sum[l][r];
    else return sum[1][n]^sum[l+1][r-1];
}
bool f;
int boxl[255],boxr[255];
void solve(int k){
    if (k==1){
        for (int l=n;l>=1;l--){
            bool End=0;
            int r=0;
            for (int j=(l-(n-2)+n)%n;j<=l;j+=3){
                if (s(0,(l+1)%n,j)==b[k]){
                    r=j;
                    break;
                }
            }
            boxl[1]=(l+1)%n;
            boxr[1]=r;
            r++;
            for (int j=k+1;j<=(m+k-2)%m;j++){
                int x=j%m,t=r;
                while (s(0,t,r)!=b[x]){
                    if (r>=l){
                        End=1;
                        break;
                    }
                    r++;
                }
                if (End==1) break;
                boxl[x]=t;
                boxr[x]=r;
                r++;
            }
            if (End==1) continue;
            if (s(0,r,l)==b[(k-1+m)%m]&&(l-r+n)%n%3==1){
                f=1;
                boxl[m]=r+1;
                boxr[m]=l;
            }
        }
    }
    /*if (k==2){
        for (int l=n;l>=1;l--){
            bool End=0;
            int r=0;
            for (int j=(l-(n-2)+n)%n;j<=l;j+=3){
                if (s(0,(l+1)%n,j)==b[k]){
                    r=j;
                    break;
                }
            }
            boxl[1]=l+1;
            boxr[1]=r;
            r++;
            for (int j=k+1;j<=(m+k-2)%m;j++){
                int x=j%m,t=r+1;
                while (s(0,t,r)!=b[x]){
                    if (r>=l){
                        End=1;
                        break;
                    }
                    r++;
                }
                if (End==1) break;
                boxl[x]=t;
                boxr[x]=r;
                r++;
            }
            if (End==1) continue;
            if (s(0,r+1,l)==b[(k-1+m)%m]&&(l-r+n)%n%3==2){
                f=1;
                boxl[m]=r+1;
                boxr[m]=l;
            }
        }
    }
    /*if (k==m-1){
        for (int l=n;l>=1;l--){
            bool End=0;
            int r=0;
            for (int j=(l-(n-2)+n)%n;j<=l;j+=3){
                if (s(0,(l+1)%n,j)==b[k]){
                    r=j;
                    break;
                }
            }
            boxl[1]=l+1;
            boxr[1]=r;
            r++;
            for (int j=k+1;j<=(m+k-2)%m;j++){
                int x=j%m,t=r+1;
                while (s(0,t,r)!=b[x]){
                    if (r>=l){
                        End=1;
                        break;
                    }
                    r++;
                }
                if (End==1) break;
                boxl[x]=t;
                boxr[x]=r;
                r++;
            }
            if (End==1) continue;
            if (s(0,r+1,l)==b[(k-1+m)%m]&&(l-r+n)%n%3==1){
                f=1;
                boxl[m]=r+1;
                boxr[m]=l;
            }
        }
    }

    /*if (k==m){
        for (int r=n;r>=1;r--){
            bool End=0;
            int r=0;
            for (int j=(l-(n-2)+n)%n;j<=l;j+=3){
                if (s(0,(l+1)%n,j)==b[k]){
                    r=j;
                    break;
                }
            }
            boxl[1]=l+1;
            boxr[1]=r;
            r++;
            for (int j=k+1;j<=(m+k-2)%m;j++){
                int x=j%m,t=r+1;
                while (s(0,t,r)!=b[x]){
                    if (r>=l){
                        End=1;
                        break;
                    }
                    r++;
                }
                if (End==1) break;
                boxl[x]=t;
                boxr[x]=r;
                r++;
            }
            if (End==1) continue;
            if (s(0,r+1,l)==b[(k-1+m)%m]&&(l-r+n)%n%3==1){
                f=1;
                boxl[m]=r+1;
                boxr[m]=l;
            }
        }
    }*/
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while (T--){
        cin>>n>>m;
        for (int i=1;i<=n;i++) cin>>a[i];
        for (int i=1;i<=m;i++) cin>>b[i];
        a[0]=a[n],b[0]=b[m];
        for (int i=1;i<=n;i++) sum[i][i]=a[i];
        for (int i=1;i<=n;i++){
            for (int j=i+1;j<=n;j++){
                sum[i][j]=sum[i][j-1]^a[j];
            }
        }
        if (C==3){
            if (sum[1][n]==b[1]){
                cout<<"Yes\n";
                for (int i=1;i<n;i++){
                    cout<<"1 ";
                }
                cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
            continue;
        }
        solve(1);//a_1
        //solve(2);//a_2
        //solve(m-1);//a_{n-1}
        //solve(m);//a_n
       if (f==1){
            cout<<"Yes\n";
            for (int i=1;i<=n-m;i++){
                cout<<"1 ";
            }
            cout<<endl;
       }
       else{
            cout<<"No\n";
       }
    }
}
