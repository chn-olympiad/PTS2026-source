#include<bits/stdc++.h>
using namespace std;
long long a[250];
long long b[250];
long long undo[250][250],forced[250];
long long c,t,n,m;
bool check(long long i,long long times){
    deque<int> dq(a, a+n);
    for(int j=0;j<times;j++){
        int op=((i>>j)&1)+1;
        if (op == 1) {
            int x = dq.front(); dq.pop_front();
            int y = dq.front(); dq.pop_front();
            dq.push_back(x ^ y);
        } else if (op == 2) {
            int x = dq.back(); dq.pop_back();
            int y = dq.back(); dq.pop_back();
            dq.push_front(x ^ y);
        }
    }
    for(int j=0;j<m;j++){
        if(dq[j]!=b[j])return false;
    }
    /*for(int j=0;j<m;j++){
        cout<<b[j]<<" ";
    }
    cout<<endl;*/
    //cout<<i<<' '<<times<<endl;
    return true;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    for(t;t>0;t--){
        cin>>n>>m;
        long long guess1=0,guess2=0;
        for(int i=0;i<n;i++){
            cin>>a[i];
        }
        for(int i=0;i<m;i++){
            cin>>b[i];
        }
        if(m==1){
            for(int i=0;i<n;i++){
                guess1^=a[i];
            }
            if(guess1==b[0]){
                cout<<"Yes"<<endl;
                for(int i=0;i<n-m;i++){
                    cout<<"1 ";
                }
                cout<<endl;
            }
            else cout<<"No"<<endl;
        }
        else if(c==1||c==2){
            bool flag=true;
            for(long long i=0;i<(1<<n-m);i++){
                if(check(i,n-m)){
                    cout<<"Yes"<<endl;
                    for(int j=0;j<n-m;j++){
                        int op=((i>>j)&1)+1;
                        cout<<op<<" ";
                    }
                    cout<<endl;
                    flag=false;
                    break;
                }
            }
            if(flag)cout<<"No"<<endl;
        }
        else {
            int buca[30],bucb[30],bucop[30];
            for(int i=0;i<n;i++){
                for(int j=0;j<30;j++){
                    if((a[i]>>j)&1)buca[j]++;
                }
            }
            for(int i=0;i<m;i++){
                for(int j=0;j<30;j++){
                    if((a[i]>>j)&1)bucb[j]++;
                }
            }
            for(int i=0;i<30;i++){
                bucop[i]=buca[i]-bucb[i];
            }
            deque<int> dq(a, a+n);
            for(int i=0;i<n-m;i++){
                for(int j=0;j<n-i;j++){
                    undo[i][j]=dq[j];
                }
                int p,q,r,s;
                p=dq.front();
                dq.pop_front();
                q=dq.front();
                r=dq.back();
                dq.pop_back();
                s=dq.back();
                q&=p;
                s&=r;
                for(int j=0;j<30;j++){
                    if(((q>>j)&1)*2>bucop[j]||((q>>j)&1)*2!=bucop[j]&&i==n-m-1)forced[i]|=1;
                    if(((s>>j)&1)*2>bucop[j]||((s>>j)&1)*2!=bucop[j]&&i==n-m-1)forced[i]|=2;
                    if(forced[i]==3)break;
                }
                if(forced[i]==0){
                    memset(bucop,0,sizeof(bucop));
                    for(int j=0;j<n-i;j++){
                        undo[i][j]=dq[j];
                        for(int k=0;k<30;k++){
                            bucop[k]+=(dq[j]>>k)&1;
                        }
                    }
                    for(int j=0;j<30;j++){
                        bucop[j]-=bucb[j];
                    }
                    dq.push_back(r);
                    dq.push_back(p^dq.front());
                    dq.pop_front();
                }
                else if(forced[i]==1){
                    memset(bucop,0,sizeof(bucop));
                    for(int j=0;j<n-i;j++){
                        for(int k=0;k<30;k++){
                            bucop[k]+=(dq[j]>>k)&1;
                        }
                    }
                    for(int j=0;j<30;j++){
                        bucop[j]-=bucb[j];
                    }
                    dq.push_front(p);
                    dq.push_front(r^dq.back());
                    dq.pop_back();
                }
                else if(forced[i]==2){
                    memset(bucop,0,sizeof(bucop));
                    for(int j=0;j<n-i;j++){
                        undo[i][j]=dq[j];
                        for(int k=0;k<30;k++){
                            bucop[k]+=(dq[j]>>k)&1;
                        }
                    }
                    for(int j=0;j<30;j++){
                        bucop[j]-=bucb[j];
                    }
                    dq.push_back(r);
                    dq.push_back(p^dq.front());
                    dq.pop_front();
                }
                else {
                    memset(bucop,0,sizeof(bucop));
                    int j;
                    for(j=i;j>=0;j--){
                        if(forced[j]==0){
                            for(int k=0;k<n-j;k++){
                                dq[k]=undo[j][k];
                                forced[j]=1;
                                i=j;
                                break;
                            }
                        }
                    }
                    if(j==-1){
                        cout<<"No"<<endl;
                        break;
                    }
                }
            }
            cout<<"Yes"<<endl;
            for(int i=0;i<n-m;i++){
                cout<<(2-forced[i])%2+1<<" ";
            }
            cout<<endl;
        }
    }
    return 0;
}
