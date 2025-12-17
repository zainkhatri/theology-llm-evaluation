#include "algo.h"
#include "timer.h"
#include <stdbool.h>

typedef struct {
    uint32_t time_s;
    uint32_t resistance;
} sample_t;

// initialize time
static uint32_t system_start_time_ms = 0;
static uint32_t last_sample_time_ms = 0;

// Rolling window for regression (use REGRESSION_WINDOW_SIZE from algo.h)
static sample_t samples[REGRESSION_WINDOW_SIZE];
static uint16_t sample_count = 0;
static uint16_t sample_index = 0;

// Cached regression statistics for O(1) incremental updates
static double sum_x = 0.0;
static double sum_y = 0.0;
static double sum_xy = 0.0;
static double sum_x2 = 0.0;

// Simple linear regression: returns slope in Ω/second
static double calculate_slope(void) {
    if (sample_count < 2) {
        return 0.0;
    }
    
    // Use pre-calculated sums (O(1) instead of O(n))
    double numerator = (sample_count * sum_xy) - (sum_x * sum_y);
    double denominator = (sample_count * sum_x2) - (sum_x * sum_x);
    
    if (denominator < 1e-6) {
        return 0.0;
    }
    
    return numerator / denominator;
}

uint16_t compute_o3_output(uint32_t resistance, float rh) {
    (void)rh;  // Unused
    
    uint32_t now_ms = timer_get_system_ms();
    
    // First call: initialize
    if (system_start_time_ms == 0) {
        system_start_time_ms = now_ms;
        last_sample_time_ms = now_ms;
    }
    
    // Sample every 15 seconds
    if (now_ms - last_sample_time_ms >= 15000) {
        uint32_t time_since_start_ms = now_ms - system_start_time_ms;
        uint32_t time_s = time_since_start_ms / 1000;
        
        // Store old sample before overwriting (for circular buffer removal)
        sample_t old_sample = samples[sample_index];
        bool had_old_sample = (sample_count == REGRESSION_WINDOW_SIZE);
        
        // Add new sample to rolling window
        samples[sample_index].time_s = time_s;
        samples[sample_index].resistance = resistance;
        
        double new_x = (double)time_s;
        double new_y = (double)resistance;
        
        // Update statistics incrementally (O(1) operation)
        if (had_old_sample) {
            // Buffer is full - subtract old sample, add new sample
            double old_x = (double)old_sample.time_s;
            double old_y = (double)old_sample.resistance;
            
            sum_x = sum_x - old_x + new_x;
            sum_y = sum_y - old_y + new_y;
            sum_xy = sum_xy - (old_x * old_y) + (new_x * new_y);
            sum_x2 = sum_x2 - (old_x * old_x) + (new_x * new_x);
        } else {
            // Buffer not full yet - just add new sample
            sum_x += new_x;
            sum_y += new_y;
            sum_xy += new_x * new_y;
            sum_x2 += new_x * new_x;
        }
        
        sample_index = (sample_index + 1) % REGRESSION_WINDOW_SIZE;
        
        if (sample_count < REGRESSION_WINDOW_SIZE) {
            sample_count++;
        }
        
        last_sample_time_ms = now_ms;
    }
    
    // Need at least 2 samples for regression
    if (sample_count < 2) {
        return 0;
    }
    
    // Calculate slope using linear regression
    double slope = calculate_slope();
    
    // O3 (ppb) = 211.35 × slope - 28.277
    double o3 = O3_SLOPE_COEFFICIENT * slope + O3_SLOPE_INTERCEPT;
    
    // Clamp
    if (o3 < 0.0) {
        o3 = 0.0;
    } else if (o3 > O3_MAX_OUTPUT) {
        o3 = O3_MAX_OUTPUT;
    }
    
    return (uint16_t)(o3 + 0.5);
}
