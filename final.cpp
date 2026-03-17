// Spring 2021 Midterm 1 Q4

void func1(int& x){
    int y = computeY();
    m.lock();
    x+=y
    is_ready = true;
    m.unlock();
    cv.notify_all();
    long_running_func();
}

void_func2(int& x){
    int z = computeZ();
    m.lock()
    while(!is_ready) {
        cv.wait(m);
    }
    x = 2 * x - z;
    m.unlock();
    another_long_func()
}

mutex m; 
int x = 0;
condition_variable_any CV;
is_ready = False;

// Spring 2021 Midterm Q6
Bridge(int limit){
    int totalWeight = limit;
    std::mutex m;
    int waitRight = 0;
    int waitLeft = 0;
    condition_variable_any right;
    condition_variable_any left;
    int onRight = 0;
    int onLeft = 0;
}

void arrive(int direction, int weight){
    std::unique_lock lock(m);
    if (direction == 1){ // Right
        waitRight += weight;
    } else {
        waitLeft += weight;
    }

    while (true) { // While loop should always encode the capacity check
        if(direction == 1) {
            if(onLeft + waitLeft < totalWeight / 2 ){
                rightCapacity = totalWeight - onLeft + waitLeft;
            } else {
                rightCapacity = totalWeight / 2;
            }
            if(!(weight + onRight < rightCapacity && weight + onRight + onLeft < totalWeight)){
                right.wait(lock);
            } else {
                break;
            }
        } else {
            // Do the same exact thing for left
        }
        
    }

    // Get on the bridge since it's safe
    if(direction == 1) { // Right
            onRight += weight;
            waitRight -= weight;
    } 
    } else {
            onLeft += weight;
            waitLeft -= weight;
}

void leave(int direction, int weight){
    std::unique_lock lock(m);
    // Remove it from the bridge
    if (direction = 1){
        onRight -= weight;
        right.notify_all();
        left.notify_all();
    } else {
        onLeft -= weight;
        left.notify_all();
        right.notify_all();
    }
}