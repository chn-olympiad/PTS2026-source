#include<iostream>
#include<queue>
using namespace std;
int c,t;
int k,n;
int minn=0x3f3f3f3f,ans;
int base[505];
int into=0;
bool flag=0;
string s;
queue<int> tool;
queue<int> finl;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(int i=1;i<=53;i++){
        base[i]=base[i-1]+i;
    }
    for(int i=1;i<=53;i++){
        base[i]*=2;
    }
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        flag=0;
        for(int i=0;i<s.size();i++){
            if(s[i]!='0'){
                flag=1;
                break;
            }
        }
        if(flag==0){
            k*=2;
            minn=0x3f3f3f3f;
            if((n+2)*(n-1)>k){
                cout<<"Impossible"<<endl;
            }else{
                for(int i=n;true;i++){
                    if((2*i-n+2)*(n-1)>k){
                        break;
                    }
                    int tpk=k-(2*i-n+2)*(n-1);
                    int tp=n-1;
                    ans=0;
                    while(tpk>0){
                        if(tpk>=base[tp]){
                            tpk-=base[tp];
                            tool.push(tp);
                            ans+=(1+tp);
                        }else{
                            tp--;
                        }
                    }
                    ans+=i;
                    if(minn>ans){
                        into=i;
                        minn=ans;
                        while(!finl.empty()){
                            finl.pop();
                        }
                        while(!tool.empty()){
                            finl.push(tool.front());
                            tool.pop();
                        }
                    }else{
                        while(!tool.empty()){
                            tool.pop();
                        }
                    }
                }
                for(int i=1;i<=into;i++){
                    cout<<"0";
                }
                while(!finl.empty()){
                    cout<<"1";
                    for(int i=1;i<=finl.front();i++){
                        cout<<"0";
                    }
                    finl.pop();
                }
                cout<<endl;
            }
        }
    }
}