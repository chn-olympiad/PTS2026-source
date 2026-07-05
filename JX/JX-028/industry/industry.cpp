#include<iostream>
#include<cstring>
using namespace std;
const int N=100005;
const int M=200005;
int n,m;
int w,r,z;
int x,y;
int midot;
int c;
int head[N],ver[M],nxt[M],tot=0,pn[N];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>x>>y;
        pn[x]++;
        pn[y]++;
    }
    int midot;
    for(int i=1;i<=n;i++){
        if(pn[i]>1){
            midot=i;
        }
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>x>>y>>z>>w>>r;
        if(x!=midot&&y!=midot){
            if(z&&w){
                if(r==0){
                    cout<<"0"<<endl;
                }else if(r==1){
                    cout<<"3"<<endl;
                }else if(r==2){
                    cout<<"7"<<endl;
                }else{
                    cout<<"9"<<endl;
                }
            }else if(z|w){
                cout<<min(3,r)<<endl;
            }else if(!z&&!w){
                if(r<3){
                    cout<<"0"<<endl;
                }else{
                    cout<<"1"<<endl;
                }
            }
        }else{
            if(z&&w){
                if(r==0){
                    cout<<"0"<<endl;
                }else if(r==1){
                    cout<<"2"<<endl;
                }else{
                    cout<<"4"<<endl;
                }
            }else if(!z&&!w){
                cout<<min(1,max(0,r-1))<<endl;
            }else{
                cout<<min(2,r)<<endl;
            }
        }
    }
}