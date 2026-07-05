#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

//0-indexed, permutation 0~n-1
int c,t;
int bcj[30010];

int getf(int x)
{
    if(bcj[x]==-1) return -1;
    if(bcj[x]==x) return x;
    return bcj[x]=getf(bcj[x]);
}

int insert(int ind)
{
    if(bcj[ind]==-1)
    {
        bcj[ind]=ind;
        if(ind>0&&getf(ind-1)!=-1) bcj[ind-1]=ind;
        if(getf(ind+1)!=-1) bcj[ind]=ind+1;
        return ind;
    }
    ind=getf(ind)+1;
    bcj[ind]=ind;
    if(ind>0&&getf(ind-1)!=-1) bcj[ind-1]=ind;
    if(getf(ind+1)!=-1) bcj[ind]=ind+1;
    return ind;
}

void init(int _c,int _t)
{
    c=_c,t=_t;
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/

int lr[30010];

vector<int>perm(int n)
{
    for(int i=0;i<=n;i++) bcj[i]=-1,lr[i]=0;
    int l=0,r=n-1,mid;
    // ofstream cout("test_output.txt",ios::out);
    int last_respond=1,last_respond_till_the_left=0,last_respond_till_the_right=0;//in which the last respond of query is described.
    if(c!=9&&c!=10)
        while(l<=r)
        {
            mid=(l+r+1)>>1;
            int respond_ans=query(mid,n-1);
            // cout<<mid<<" "<<r<<" "<<respond_ans<<endl;
            if(respond_ans==0) r=mid-1;
            else l=mid;
            if(l==r)
            {
                last_respond_till_the_right=respond_ans;
                break;
            }
        }
    else l=r=0;
    vector<int>ans(n);
    int pos0=l;
    ans[pos0]=-1;
    bcj[pos0]=pos0;
    // cout<<0<<" "<<pos0<<endl;
    int cur_l=l,cur_r=r;//in which the current is described.
    // int last_respond=1,last_respond_till_the_left=0,last_respond_till_the_right=0;//in which the last respond of query is described.
    int last_i_no_skip=0;
    if(c==13||c==14)
    {
        for(int i=1;i<n;i++)
        {
            if(last_respond>i)
            {
                int ind=getf(cur_l)+1;
                // cout<<ind<<endl;
                bcj[ind]=(getf(ind+1)!=-1?ind+1:ind);
                ans[ind]=i;
                if(ind>0&&getf(ind-1)!=-1) bcj[ind-1]=ind;
                continue;
            }
            if(cur_r==n-1||query(cur_l,n-1)<=i)
            {
                int l=0,r=cur_l-1,mid;
                while(l<=r)
                {
                    mid=(l+r+1)>>1;
                    last_respond=query(mid,cur_r);
                    // cout<<mid<<" "<<cur_r<<endl;
                    if(last_respond<=i) r=mid-1;
                    else l=mid;
                    if(l==r) break;
                }
                ans[l]=i;
                bcj[l]=(getf(l+1)!=-1?l+1:l);
                if(l>0&&getf(l-1)!=-1) bcj[l-1]=l;
                // cout<<"left: "<<i<<" "<<l<<endl;
                cur_l=l;
            }
            else
            {
                int l=cur_r+1,r=n-1,mid;
                while(l<=r)
                {
                    mid=(l+r+1)>>1;
                    last_respond=query(cur_l,mid-1);
                    // cout<<cur_l<<" "<<mid-1<<endl;
                    if(last_respond<=i) l=mid;
                    else r=mid-1;
                    if(l==r) break;
                }
                ans[l]=i;
                bcj[l]=(getf(l+1)!=-1?l+1:l);
                if(l>0&&getf(l-1)!=-1) bcj[l-1]=l;
                // cout<<"right: "<<i<<" "<<l<<endl;
                cur_r=r;
            }
            if(last_respond<=i)
                last_respond=query(cur_l,cur_r);
            // cout<<last_respond<<endl;
        }
        ans[pos0]=0;
        return ans;
    }
    //by binary searching, grant the position of each number or report that it's portable.
    //if query returns >i, it means i exists. otherwise i doesn't exist. if current >i, it means i is portable.
    //here's the proof why the above matters.
    //if query returns >i but i is included, that must mean one of 0~i-1 is missing.
    //but in our loop, we count the numbers one by one.
    //so every 0~i-1 is included in the current section.
    //it can be proved that the algorithm stands O(n log n).
    for(int i=1;i<n;i++)
    {
        // for(int i=0;i<n;i++) cout<<bcj[i]<<" ";
        // cout<<endl;
        // if(i==3)
        //     cout<<i<<" "<<last_respond_till_the_left<<" "<<last_respond_till_the_right<<endl;
        if(min(last_respond_till_the_left,last_respond_till_the_right)>i)//because we cannot find a position that satisfies [l+1,r] with i doesn't exist and [l,r] exists. The actual l isn't where number i is.
        {
            int ind=insert(cur_l);
            ans[ind]=i;
            // cout<<i<<" "<<ind<<endl;
            continue;//i is skipped.
        }
        //so first we decide whether the number i is at the right or at the left.
        if(i==1){if(query(cur_l,n-1)<=i) lr[i]=1; else lr[i]=2;}
        else
        {
            if(lr[last_i_no_skip]==1){if(last_respond<=i) lr[i]=1; else lr[i]=2;}
            else{if(last_respond<=i) lr[i]=2; else lr[i]=1;}
        }
        // cout<<lr[i]<<endl;
        if(lr[i]==1)//left
        {
            // if(c%10==3||c%10==4)
            // {
            //     int l=0,r=cur_l-1,mid;
            //     while(l<=r)
            //     {
            //         mid=(l+r+1)>>1;
            //         last_respond=query(mid,cur_r);
            //         // cout<<mid<<" "<<cur_r<<endl;
            //         if(last_respond<=i) r=mid-1;
            //         else l=mid;
            //         if(l==r) break;
            //     }
            //     ans[l]=i;
            //     bcj[l]=(getf(l+1)!=-1?l+1:l);
            //     if(l>0&&getf(l-1)!=-1) bcj[l-1]=l;
            //     // cout<<"left: "<<i<<" "<<l<<endl;
            //     cur_l=l;
            // }
            // else
            // {
            while((last_respond=last_respond_till_the_right=query(--cur_l,n-1))<=i);
            ans[insert(cur_l)]=i;
            // cout<<i<<" "<<cur_l<<endl;
            // }
        }
        else
        {
            // if(c%10==3||c%10==4)
            // {
            //     int l=cur_r+1,r=n-1,mid;
            //     while(l<=r)
            //     {
            //         mid=(l+r+1)>>1;
            //         last_respond=query(cur_l,mid-1);
            //         // cout<<cur_l<<" "<<mid-1<<endl;
            //         if(last_respond<=i) l=mid;
            //         else r=mid-1;
            //         if(l==r) break;
            //     }
            //     ans[l]=i;
            //     bcj[l]=(getf(l+1)!=-1?l+1:l);
            //     if(l>0&&getf(l-1)!=-1) bcj[l-1]=l;
            //     // cout<<"right: "<<i<<" "<<l<<endl;
            //     cur_r=r;
            // }
            // else
            // {
            while((last_respond=last_respond_till_the_left=query(0,++cur_r))<=i);
            ans[insert(cur_r)]=i;
            // cout<<i<<" "<<cur_r<<endl;
            // }
        }
        // if(c%10==3||c%10==4)
        //     if(last_respond<=i)
        //         last_respond=query(cur_l,cur_r);

        // cout<<last_respond<<endl;
        // cout<<i<<" "<<last_respond<<endl;
        if(!last_respond_till_the_left) last_respond_till_the_left=query(0,cur_r);
        if(!last_respond_till_the_right) last_respond_till_the_right=query(cur_l,n-1);
        last_i_no_skip=i;
    }
    ans[pos0]=0;
    return ans;
}