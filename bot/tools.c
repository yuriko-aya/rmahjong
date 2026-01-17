/* Copyright (C) 2009 Stanislav Bohm 
 
  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.
 
  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.
 
  You should have received a copy of the GNU General Public License
  along with this program; see the file COPYING. If not, see 
  <http://www.gnu.org/licenses/>.
*/


#include "tools.h"
#include <string.h>

#define MAX_CACHE_N 140
#define MAX_CACHE_K 20

static double combination_cache[MAX_CACHE_N][MAX_CACHE_K];
static int cache_initialized = 0;

static void init_combination_cache() {
	if (cache_initialized) return;
	
	memset(combination_cache, 0, sizeof(combination_cache));
	int n, k;
	
	// Build Pascal's triangle
	for (n = 0; n < MAX_CACHE_N; n++) {
		combination_cache[n][0] = 1.0;
		if (n < MAX_CACHE_K) {
			combination_cache[n][n] = 1.0;
		}
	}
	
	for (n = 2; n < MAX_CACHE_N; n++) {
		for (k = 1; k < MAX_CACHE_K && k < n; k++) {
			combination_cache[n][k] = combination_cache[n-1][k-1] + combination_cache[n-1][k];
		}
	}
	
	cache_initialized = 1;
}

static int factorial(int x) {
	int v = 1;
	int i;
	for (i = 2; i <= x; i++) {
		v *= i;
	} 
	return v;
}

int combinations(int n, int k) {
	if (n < k) {
		return 0;
	}

	if (n - k < k) {
		k = n - k;
	}

	int s = 1; 
	int i;
	for (i = n - k + 1; i <= n; i++) {
		s *= i;
	}
	return s / factorial(k);
}

static double factorial_d(int x) {
	double v = 1;
	int i;
	for (i = 2; i <= x; i++) {
		v *= i;
	} 
	return v;
}

double combinations_d(int n, int k) {
	init_combination_cache();
	
	if (n < k) {
		return 0;
	}

	if (n - k < k) {
		k = n - k;
	}
	
	// Use cache if within bounds
	if (n < MAX_CACHE_N && k < MAX_CACHE_K) {
		return combination_cache[n][k];
	}

	// Fall back to calculation for large values
	double s = 1; 
	int i;
	for (i = n - k + 1; i <= n; i++) {
		s *= i;
	}
	return s / factorial_d(k);
}
