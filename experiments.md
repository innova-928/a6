(This is a template. Delete this line and fill in the sections below)
# Threaded Merge Sort Experiments


## Host 1: [Github Codespaces]

- CPU: AMD EPYC 7763 (2) @ 3.243GHz
- Cores: 2
- Cache size (if known): 256MiB
- RAM: 7929MiB
- Storage (if known): 32GiB
- OS: Ubuntu 20.04.6 LTS x86_64

### Input data

The data contained a list of 1000000000 radom number genrated by shuff -i-N, msort needs 19.634 seconds

### Experiments

*Replace X, Y, Z with the number of threads used in each experiment set.*

#### 1 Threads

Command used to run experiment: `MSORT_THREADS=1 ./tmsort 100000000 < test.txt > /dev/null`

Sorting portion timings:

1. _21.503_____ seconds
2. _21.442_____ seconds
3. _21.457_____ seconds
4. _21.343_____ seconds

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort 100000000 < test.txt > /dev/null`

Sorting portion timings:

1. _17.411_____ seconds
2. _17.295_____ seconds
3. _17.509_____ seconds
4. _17.268_____ seconds

#### 4 Threads

Command used to run experiment: `MSORT_THREADS=4 ./tmsort 100000000 < test.txt > /dev/null`

Sorting portion timings:

1. _17.555_____ seconds
2. _17.392_____ seconds
3. _17.555_____ seconds
4. _17.434_____ seconds

*repeat sections as needed*

## Host 2: [NAME]

*use Host 1 template to fill this section*


## Observations and Conclusions

*Reflect on the experiment results and the optimal number of threads for your concurrent merge sort implementation on different hosts or platforms. Try to explain why the performance stops improving or even starts deteriorating at certain thread counts.*


