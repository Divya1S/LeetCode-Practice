//Brute force 
//This approach checks how many trains are at the station at the exact moment each train arrives 
// Becoz the number of occupied platforms only increases when a train arrives the maximum overlap or intersection must occur at one of the arrival times.

// For every train i count all trains j whose interval [Arrival[j], Departure[j]] includes Arrival[i] (using <= and >= since a platform cannot be shared if one train departs at the exact minute another arrives)

class Solution{
    public:
    int findPlatform(vector<int>& Arrival, vector<int>& Departure){
        int n = Arrival.size();
        int maxPlatforms = 0;

        //Note:
        //i : represents the train whose arrival time we are currently checking 
        //j : represents every train we examine to see whether it is present at that time

        for (int i = 0; i < n; i++) {
            int platformsNeeded = 0;

            //Arrival[j] <= Arrival[i]: This checks whether train j has already arrived ty the time train i arrives 
            //Arrival[j] = 900;
            //Arrival[i] = 940;
            //Since 900 < 940 train j has already arrived 

            //Departure[j] >= Arrival[i]: This checks whether train j has not departed before train i arrives
            //Departure[j] = 1200;
            //Arrival[i] = 940;
            //Since 1200 > 940, train j is still at the station
            //We use && becoz both conditions must be true 
            //1.The train must have already arrived 
            //2. Train must not have departed yet
            for (int j = 0; j < n; j++) {
                if (Arrival[j] <= Arrival[i] && Departure[j] >= Arrival[i]) {
                    platformsNeeded++;
                }
            }

            maxPlatforms = max(maxPlatforms, platformsNeeded);
        }

        return maxPlatforms;
    }
};

// TC: O(N^2)
// due to nested loops checking every train against every arrival time 

// SC: O(1)

// Sorting + Two Pointer (Sweep Line) Approach
// By sorting the arrival and departure times independently we can process every event in chronological order 
// You do not need to track which specific train is leaving, only that a train arrives (requiring a platform) or departs (freeing one up)

class Solution{
    public:
    int findPlatform(vector<int>& Arrival, vector<int>& Departure){
        int n = Arrival.size();

        //sort both arrays independently to process the events in chronological order 
        sort(Arrival.begin(), Arrival.end());
        sort(Departure.begin(), Departure.end());

        int iptr = 0;
        int jptr = 0;

        int maxPlatforms = 0;
        int platformsNeeded = 0;
        
        while(iptr < n && jptr < n) {
            //if the train arrives before or at the exact same time another departs 
            //we need an additional platform 
            if (Arrival[iptr] <= Departure[jptr]) {
                platformsNeeded++;
                iptr++;
            }
            //Otherwise a train has departed freeing up a platform
            else {
                platformsNeeded--;
                jptr++;
            }

            //Track the peak number of platforms occupied at any point 
            maxPlatforms = max(maxPlatforms, platformsNeeded);
        }

        return maxPlatforms;
    }
};

// TC: O(NlogN)
// sorting both arrays takes O(NlogN) time 
// two pointer traversal takes O(2N) 

// SC: O(1)
// or O(logN) if we are counting the recursion stack space used by sort