#include <cassert>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Twitter {
    vector<pair<int,int>>tweets;
    unordered_map<int,vector<int>>followees;
public:
    Twitter() {
        
    }
    bool match(int id,vector<int>& temp2){
        for(int i=0;i<temp2.size();i++){
            if(id==temp2[i])
            return true;
        }
        return false;
    }
    void postTweet(int userId, int tweetId) {
        tweets.push_back({userId,tweetId});
    }
    
    vector<int> getNewsFeed(int userId) {
        vector<int>ans;
        vector<int>temp1=followees[userId];
        temp1.push_back(userId);
        for(int i=tweets.size()-1;i>=0 && ans.size()<10;i--){
            if(match(tweets[i].first,temp1)) ans.push_back(tweets[i].second);
        }
        return ans;
        
    }
    
    void follow(int followerId, int followeeId) {
        followees[followerId].push_back(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        vector<int>a=followees[followerId];
        int n=a.size();
        //followees.erase(followerId);
        vector<int>temp;
        for(int i=0;i<n;i++){
            if (a[i]!=followeeId) temp.push_back(a[i]);
        }
        followees[followerId]=temp;
    }
};

int main() {
    Twitter twitter;

    assert(twitter.getNewsFeed(1).empty());

    twitter.postTweet(2, 201);  // User 2 posts first.
    twitter.postTweet(1, 101);  // User 1 posts a newer tweet.
    twitter.postTweet(3, 301);  // User 1 doesn't follow user 3.

    assert((twitter.getNewsFeed(1) == vector<int>{101}));

    twitter.follow(1, 2);
    assert((twitter.getNewsFeed(1) == vector<int>{101, 201}));

    twitter.unfollow(1, 2);
    assert((twitter.getNewsFeed(1) == vector<int>{101}));

    cout << "All Twitter demo checks passed.\n";
}