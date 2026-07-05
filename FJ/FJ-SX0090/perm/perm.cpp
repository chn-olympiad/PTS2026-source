#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

struct POS
{
    int val;
    int l,r;
};

bitset<(int)3e4+10> hasSure;
std::map<std::pair<int,int>,int> res;
int cachedQuery(int l,int r)
{
    if(l>r) std::swap(l,r);
    if(res.count(std::make_pair(l,r)))
    {
        return res[std::make_pair(l,r)];
    }
    int tmp=query(l,r);
    res[std::make_pair(l,r)]=tmp;
    return tmp;
}

void init(int c, int t)
{
    return;
}

void man_handle(std::vector<int> &result)
{
    for(;;)
    {
        int l,r;
        std::cin>>l>>r;
        if(l==-1||r==-1) break;
        std::cout<<"Query Result: "<<cachedQuery(l,r)<<"\n";
    }
    for(auto &p:result) std::cin>>p;
}

std::vector<int> perm(int n)
{
    res.clear();

    std::vector<int> result(n,-1);
    vector<POS> pos(n, {0,-1,-1});

    result[0]=cachedQuery(1,n-1);
    result[n-1]=cachedQuery(0,n-2);
    pos[result[0]]= {result[0],0,0};
    pos[result[n-1]]= {result[n-1],n-1,n-1};

    int LL=pos[0].l,RR=pos[0].l;

    if(pos[0].l==-1)
    {
        int l=1,r=n-2;
        while(l<r)
        {
            int mid=(l+r)>>1;
            if(cachedQuery(0,mid)>0) r=mid;
            else l=mid+1;
        }
        result[l]=0;
        pos[0]={0,l,l};
        LL=RR=pos[0].l;
    }

    for(int want=1; want<n; want++)
    {
//        cout<<"Want="<<want<<" "<<LL<<" "<<RR<<endl;
        if(pos[want].l!=-1){
//            cout<<"Got Pos:"<<pos[want].l<<"\n";
            LL=min(LL,pos[want].l);
            RR=max(RR,pos[want].r);
            continue;
        }
        if(LL<RR&&cachedQuery(LL,RR)>want)
        {
//            cout<<"inRange"<<LL<<" "<<RR<<endl;
            pos[want]={want,LL,RR};
            continue;
        }
        if(cachedQuery(LL,n-2)>want)
        {
//            cout<<"inR
            int l=RR+1,r=n-2;
            while(l<r)
            {
                int mid=(l+r)>>1;
                if(cachedQuery(LL,mid)>want) r=mid;
                else l=mid+1;
            }
            pos[want]= {want,l,l};
            RR=l;
            result[l]=want;
//            cout<<l<<endl;
            continue;
        }
        if(cachedQuery(1,RR)>want)
        {
//            cout<<"inLeft";

            int l=0,r=LL-1;
            while(l<r)
            {
                int mid=(l+r)%2+((l+r)>>1),tmp=cachedQuery(mid,RR);
//                cout<<l<<" "<<r<<" "<<mid<<" "<<tmp<<" "<<"\n";
                if(tmp>want) l=mid;
                else r=mid-1;
            }
            pos[want]= {want,l,l};
            LL=l;
            result[l]=want;
//            cout<<l<<endl;
            continue;
        }
//        cout<<"Do Nothing.\n";
    }

    sort(pos.begin(),pos.end(),[](auto a,auto b)
    {
        return (a.r-a.l)<(b.r-b.l);
    });
//    cout<<pos.back().r-pos.back().l<<"\n";
    for(auto tmp:pos)
    {
        for(int j=tmp.l; j<=tmp.r; j++)
        {
            if(result[j]==-1)
            {
                result[j]=tmp.val;
                break;
            }
        }
    }
//    cout<<"\n";
//    for(auto p:result) cout<<p<<" ";
//    cout<<"\n";
    return result;
}
