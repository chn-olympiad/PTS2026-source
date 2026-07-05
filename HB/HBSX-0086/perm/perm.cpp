#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

int a[(int)3e4+5];
//wa! jiao hu ti!!!
int typ;
struct QueryLog{
    int l,r;
    int res;
};
vector<QueryLog> data;

bool cmp(QueryLog log_1,QueryLog log_2){
    if(log_1.res==log_2.res)return log_1.r>log_2.r;
    return log_1.res<log_2.res;
}
void init(int c, int t) {

    //debug with cerr
    // freopen("debug.log","w",stderr);

    typ=c;
    // srand(time(0));
    return;
}
std::vector<int> perm(int n) {
    // query(0, 3);
    // query(3, 4);
    // query(1, 5);
    // query(3, 5);
    // return std::vector<int>{4, 2, 5, 3, 0, 1};
    memset(a,1,sizeof(a));
    //wo yao hen hen de pian fen
    //special case A =10pts
    data.clear();
    vector<int> res(n,-1);
    if(typ==9 || typ==10){
        //p_0=0
        for(int i=1;i<n;i++){
            int tmp=query(0,i);
            QueryLog datalog;
            datalog.l=0;
            datalog.r=i;
            datalog.res=tmp;
            data.push_back(datalog);
        }
        sort(data.begin(),data.end(),cmp);

        // cerr<<"data:";
        // for(int i=0;i<=n-2;i++){
        //     cerr<<data[i].r<<" "<<data[i].res<<"\n";
        // }cerr<<"\n";

        res[0]=1;
        vector<int> cache;
        cache.push_back(-1);
        int lst=-1,cnt=1;
        for(int i=0;i<=n-2;i++){
            if(data[i].res!=lst){
                lst=data[i].res;
                res[data[i].r+1]=lst;
                cache.push_back(lst);
                // cerr<<lst<<"\n";
                a[lst+cnt]=0;
            }
            // res[data[i].r+1]=lst+cnt;
            // a[lst+cnt]=0;
        }
        cache.push_back(1e9+7);
        if(res[1]<0){
            // cerr<<cache[1];
            if(cache[1]==2){
                res[1]=1;
            }
            else{
                while(cache[cnt]+1>=cache[cnt+1]){
                    cnt++;
                }
                    cache[cnt]++;
                    res[1]=cache[cnt];
                
            }
        }
        for(int i=2;i<n;i++){
            if(res[i]<0){
                
                // int tmp;
                // for(int j=1;j<n;j++){
                //     cerr<<a[j]<<" ";
                //     if(a[j]){
                //         tmp=j;
                //         break;
                //     }
                // }
                // // res[i]=n-1;
                // res[i]=tmp;
                // cerr<<"\n"<<i<<"\n";
                // break;
                while(cache[cnt]+1>=cache[cnt+1]){
                    cnt++;
                }
                    cache[cnt]++;
                    res[i]=cache[cnt];
                
            }
        }
        res[0]=0;

        // cerr<<"res:";
        // for(int i=0;i<n;i++){
        //     cerr<<res[i]<<" ";
        // }cerr<<"\n";

        return res;
    }
    //find:0
    int l=0,r=n;
    int mid;
    while(l<r){
        QueryLog datalog;
        mid=(l+r)/2+1;
        // cerr<<l<<" "<<mid<<" "<<r<<"\n";
        // cerr<<"query:"<<l<<" "<<mid-1<<"\n";
        if(l>mid-1)break;
        int flag=query(l,mid-1);
        datalog.l=l;
        datalog.r=mid-1;
        datalog.res=flag;
        // cerr<<"flag:"<<flag<<"\n";
        if(flag){
            r=mid-1;
        }else{
            l=mid;
        }
    }
    //l=pos0
    int pos0=l;
    l=0,r=n;
    res[pos0]=0;
    //special B
    // cerr<<"Hey!it is "<<pos0<<"\n";
    if(typ==11 || typ==12){
        int t1=pos0-1,t2=pos0,k=1;
        while(t1>=0 && t2<n){
            // cerr<<t1<<" "<<t2<<"\n";
            int tmp=query(t1,t2);
            while(tmp!=k+1){
                t2++;
                res[t2]=k;
                // t2++;
                k++;
                // cerr<<t1<<" "<<t2<<"\n";
                tmp=query(t1,t2);
            }
            res[t1]=k;
            t1--;
            k++;
        }
        while(t1>=0){
            res[t1]=k;
            t1--;
            k++;
        }
        while(t2<n-1){
            t2++;
            res[t2]=k;
            // t2++;
            k++;
        }
    }else{
        //bao li
        for(int i=pos0+1;i<n;i++){
            int tmp=query(pos0,i);
            QueryLog datalog;
            datalog.l=pos0;
            datalog.r=i;
            datalog.res=tmp;
            data.push_back(datalog);
        }
        sort(data.begin(),data.end(),cmp);

        // cerr<<"data:";
        // for(int i=0;i<=n-2;i++){
        //     cerr<<data[i].r<<" "<<data[i].res<<"\n";
        // }cerr<<"\n";

        // res[0]=1;
        vector<int> cache;
        cache.push_back(-1);
        int lst=-1,cnt=1;
        for(int i=pos0;i<=n-2;i++){
            if(data[i].res!=lst){
                lst=data[i].res;
                res[data[i].r+1]=lst;
                cache.push_back(lst);
                // cerr<<lst<<"\n";
                a[lst+cnt]=0;
            }
            // res[data[i].r+1]=lst+cnt;
            // a[lst+cnt]=0;
        }
        cache.push_back(1e9+7);
        if(res[pos0+1]<0){
            // cerr<<cache[1];
            if(cache[1]==2){
                res[1]=1;
            }
            else{
                while(cache[cnt]+1>=cache[cnt+1]){
                    cnt++;
                }
                    cache[cnt]++;
                    res[1]=cache[cnt];
                
            }
        }
        for(int i=2;i<n;i++){
            if(res[i]<0){
                
                // int tmp;
                // for(int j=1;j<n;j++){
                //     cerr<<a[j]<<" ";
                //     if(a[j]){
                //         tmp=j;
                //         break;
                //     }
                // }
                // // res[i]=n-1;
                // res[i]=tmp;
                // cerr<<"\n"<<i<<"\n";
                // break;
                while(cache[cnt]+1>=cache[cnt+1]){
                    cnt++;
                }
                    cache[cnt]++;
                    res[i]=cache[cnt];
                
            }
        }
    }

    // cerr<<"\nres:";
    // for(int i=0;i<n;i++){
    //     cerr<<res[i]<<" ";
    // }cerr<<"\n";
    return res;
}
