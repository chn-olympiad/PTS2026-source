#include<iostream>
#include<queue>
using namespace std;
int c,t;
int a[500],b[500];
int n,m;
bool injure=0;
bool flag=1;
deque<int> q;
deque<int> r;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        injure=0;
        cin>>n>>m;
        int time=n-m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            for(int i=2;i<=n;i++){
                a[1]=a[i] xor a[1];
            }
            if(a[1]==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=time;i++){
                    cout<<"1 ";
                }
            }else{
                cout<<"No";
            }
        }else if(n<=16&&m<=16){
            //**********
            for(int i=0;i<(1<<time);i++){
                for(int i=1;i<=n;i++){
                    q.push_back(a[i]);
                }
                int cur=i;
                for(int j=1;j<=time;j++){
                    if(cur&1){
                        // cout<<"#"<<endl;
                        int x=q.front();
                        q.pop_front();
                        x=x xor q.front();
                        q.pop_front();
                        q.push_back(x);
                    }else{
                        // cout<<"^"<<endl;
                        int x=q.back();
                        q.pop_back();
                        x=x xor q.back();
                        q.pop_back();
                        q.push_front(x);
                    }
                    // while(!q.empty()){
                    //     cout<<q.front();
                    //     r.push_back(q.front());
                    //     q.pop_front();
                    // }
                    // cout<<endl;
                    // while(!r.empty()){
                    //     q.push_back(r.front());
                    //     r.pop_front();
                    // }
                    cur=cur>>1;
                }
                bool flag=1;
                for(int i=1;i<=m;i++){
                    if(b[i]!=q.front()){
                        flag=0;
                        //break;
                    }
                    // cout<<q.front()<<" ";
                    q.pop_front();
                }
                // while(!q.empty()){
                //     cout<<q.front();
                //     q.pop_front();
                // }
                cur=i;
                if(flag){
                    cout<<"Yes"/*<<time*/<<endl;
                    for(int i=1;i<=time;i++){
                        cout<<((!(cur&1))+5)%4<<" ";
                        cur=cur>>1;
                    }
                    injure=1;
                    break;
                }
                // cout<<endl;
            }
            if(!injure){
                cout<<"No";
            }
        }
        cout<<endl;
    }
}