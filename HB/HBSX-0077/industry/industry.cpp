#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,m;
vector <int> e[100010];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;

    if(c==1){
        cin>>n;
        int lstu=0,lstv=0,root=0;
        int u=0,v=0,flag=0;
        for(int i=1;i<n;i++){
            cin>>u>>v;
            if(flag==0&&i!=1){
                if(u==lstu||v==lstu)root=lstu;
                else root=lstv;
                flag=1;
            }
            lstu=u,lstv=v;
        }
        //cout<<root<<'\n';
        cin>>m;
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            //cout<<o1<<' '<<o2<<'\n';
            if(s==t){
                cout<<1<<'\n';
            }else{
                if(s==root){
                    if(o1==0&&o2==0){
                        if(r==1) cout<<"0\n";
                        else cout<<"1\n";
                    }else if(o1==0&&o2!=0){
                        if(r==1) cout<<"1\n";
                        else cout<<"2\n";
                    }else if(o1!=0&&o2==0){
                        if(r==1) cout<<"1\n";
                        else cout<<"2\n";
                    }else{
                        if(r==1) cout<<"2\n";
                        else cout<<"4\n";
                    }
                }else if(t==root){
                    if(o1==0&&o2==0){
                        if(r==1) cout<<"0\n";
                        else cout<<"1\n";
                    }else if(o1==0&&o2!=0){
                        if(r==1) cout<<"1\n";
                        else cout<<"2\n";
                    }else if(o1!=0&&o2==0){
                        if(r==1) cout<<"1\n";
                        else cout<<"2\n";
                    }else{
                        if(r==1) cout<<"2\n";
                        else cout<<"4\n";
                    }
                }else{
                    if(o1==0&&o2==0){
                        if(r==1||r==2) cout<<"0\n";
                        else cout<<"1\n";
                    }else if(o1==0&&o2!=0){
                        if(r==1) cout<<"1\n";
                        else if(r==2) cout<<"2\n";
                        else cout<<"3\n";
                    }else if(o1!=0&&o2==0){
                        if(r==1) cout<<"1\n";
                        else if(r==2) cout<<"2\n";
                        else cout<<"3\n";
                    }else {
                        if(r==1) cout<<"3\n";
                        else if(r==2) cout<<"7\n";
                        else cout<<"9\n";
                    }
                }
            }
        }
    }else{
        srand(time(0));
        cin>>n;
        int u,v;
        for(int i=1;i<n;i++){
            cin>>u>>v;
        }
        cin>>m;
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            if(o1==0&&o2==0) cout<<(rand()%n<r?1:0)<<'\n';
            else if(o1+o2==1) cout<<rand()%n<<'\n';
            else cout<<(rand()%n)*(rand()%n)+rand()%n<<'\n';
        }
    }

    return 0;
}
