#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){}
vector<int> perm(int n){
    int L=0,R=n-1,ansl=query(1,n-1),ansr=query(0,n-2);
    vector<int>pos,val;
    vector<int>ans(n);
    for(int i=n-1;i>0;i--){
        if(ansl!=i&&ansr!=i){
            val.push_back(i);
        }else if(ansl!=i){
            ans[R]=i;
            if(i==1){
                for(int i=L+1;i<R;i++){
                    pos.push_back(i);
                }
                R=L;
                continue;
            }
            while(ansr>i-1){
                R--;
                ansr=query(0,R-1);
                pos.push_back(R);
            }
            pos.pop_back();
        }else{
            ans[L]=i;
            if(i==1){
                for(int i=L+1;i<R;i++){
                    pos.push_back(i);
                }
                L=R;
                continue;
            }
            while(ansl>i-1){
                L++;
                ansl=query(L+1,n-1);
                pos.push_back(L);
            }
            pos.pop_back();
        }
    }
    reverse(pos.begin(),pos.end());
    sort(val.begin(),val.end());
    for(int i=0;i<val.size();i++){
        ans[pos[i]]=val[i];
    }
    ans[L]=0;
    return ans;
}
/*
firstly lets think about what information cant i get,we can easily get the position of 0 in O(log) times,and how can we know the position of 1?
we can binary search from 0 ask for position of 1,but actually we can know that any number between 0 and 1 cant be identified so we can know a number if 
and only if it is  the smallest number from the front or the smallest number from the back.then lets think of a method to know the position.
first we can do binary search to know the position of 0,and again binary search to get the position of 1,and when we think of the position of 2,
if it is inside 0 and 1,then randomly choose a position inside to 2 otherwise do binary search again to get the position of 2,then the method is summarized
as:search from 1 to n-1 if its between the interval then randomly pick one otherwise we can do binary search to meet the position,nut actually the binary
search isnt very convinience,because we can use brute force to know the position,it can be O(n).while l keeps decreasing and r keep growing,
then we get a solution using 3n+log(n)times of queries but is that really smallest.we need to ask whether it is inside and whether its in the left or right
in fact the answer of whether it is inside can be done by asking the interval,so we only need to use(2n+log)times of queries but it is still too much
actually we can be greedier to ,for example ,if it is on the left,to ask whether the right of it has the number exactly greater than it,but we cannot know 
whether it is inside?in fact we can directly know tha answer when search left and right,and know whether it is on the left or right or inside,and when the 
left pointer moves left,we only need to update the answer of the right,so the answer become n+log,but how to get to n?if we can solve this problem backward
it would be okay,so the finally solution might be to use two pointers,one from the left,one from the right,and try to move backward,then,one problem is we
want the larger to move backward,but we cannot know that directly,but suppose the interval be [l,r],then we can try to save the answer of [l+1,n]and[1,r-1]
and then what we want to do is just think of the original solution,a smaller element is save in the middle earlier,so we can use a set to save the useless
element,and put the largest in the set,we try to get during the previous move what do they move,but after i finish coding i found my answer greater than n
by one,that is because when solving
*/