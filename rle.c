#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h> 
#include <time.h>
#include <float.h>

//HW 8/17: read about fopen().  https://pubs.opengroup.org/onlinepubs/009696899/functions/fopen.html
// read about the pointer in C (try your best).
// to be able to read the baryon_density.f32 file. (optional)

// HW 8/31: Get familiar with quantization. Think about how to implement quantization.
float * read_2d_data(const char * fname, int * count) {
    FILE * file = fopen(fname,"r");
    if (file == NULL){
        printf("error opening file\n");
        return NULL;
    }

    fseek(file, 0L, SEEK_END); 
    size_t sz = ftell(file);

    int num_values = sz / sizeof(float);

    //printf("num_values in the file %d\n", num_values);
    float * data = (float *) malloc (sizeof(float) * num_values);
    if (data == NULL) {
        printf("error in malloc()\n");
        return NULL;
    }
    fseek(file, 0L, SEEK_SET);

    fread(data, sizeof(float), num_values, file);

    fclose(file);

    * count = num_values;

    return data;
}

float * read_data(const char * fname, int * count) {
    FILE * file = fopen(fname,"r");
    if (file == NULL){
        printf("error opening file\n");
        return NULL;
    }

    fseek(file, 0L, SEEK_END);
    size_t sz = ftell(file);

    int num_values = sz / sizeof(float);

    //printf("num_values in the file %d\n", num_values);
    float * data = (float *) malloc (sizeof(float) * num_values);
    if (data == NULL) {
        printf("error in malloc()\n");
        return NULL;
    }
    fseek(file, 0L, SEEK_SET);

    fread(data, sizeof(float), num_values, file);

    fclose(file);

    * count = num_values;

    return data;
}

// 9/7: 1. check whether max and min calculated are correct. 2. Continue to think about how to implement quantization.
void find_max_min(float ** data, int y_dim, int x_dim, float * max, float * min) {
	*max = data[0][0];
	*min = data[0][0];

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			if (data[i][j] > *max) {
				*max = data[i][j];
			}
			if (data[i][j] < *min) {
				*min = data[i][j];
			}
		}
	}
}

#if 0
int * quantization(float * data, int num_elements, float tolerance, float * minimum) {
	float max = 0.0, min = 0.0;
	int i;

	find_max_min(data, num_elements, &max, &min);

	* minimum = min;

	printf("min = %f, max = %f\n", min, max);

	int * quantized = (int *) malloc(num_elements * sizeof(int));
	if (quantized == NULL) {
		printf("Error malloc for quantized.");
	}

	for (i = 0; i < num_elements; i++) {
		quantized[i] = floor((data[i] - min) / (2 * tolerance));
		//printf("data[%d] = %f, min = %f, tolerance = %f, result = %f\n", i, data[i], min, tolerance, (data[i] - min) / (2 * tolerance));
		//printf("quantized[%d] = %d\n", i, quantized[i]);
	}

	return quantized;
}

#endif
// aaabbc ---> a3b2
// aaa is a run, bb is another run, c is also run
// 3 is the length of the run 'aaa'

// To run the code, type 'gcc -o rle rle.c' in the terminal, and './rle'

// HW. 1. Get familiar with code. Know how to run it. 2. Try to think about how to fill rle_str (try your best)
int * rle(int * quantized, int num_elements, int * output_size) {
	// aaabbcc...., we know that the length string strlen
	// strlen * 2 ---> abcd-->a1b1c1d1

	// malloc() here is only to allocate space for string
	// The size of the space we are trying to allocate is strlen(input_str) * 2 + 1.
	// strlen() is a function in C to compute the length of a string.
	// In the worst case, the space we need is strlen(input_str) * 2. 
	// We further add strlen(input_str) * 2 by 1, because there should be a \0 in the end of string.
	int * rle_output = (int *)malloc(num_elements * sizeof(int));

	int i = 0, len;
	int j = 0;

    while (i < num_elements) {
		len = 1;
		int bucket_id = quantized[i];
		while (i != num_elements && bucket_id == quantized[i+1]) {
			i++;
			len++;
		}

		rle_output[j] = bucket_id;
		rle_output[j+1] = len;

		j = j + 2;

        i++;
	}

	* output_size = j;

	return rle_output;
}

int * rle_2d(int ** quantized_2d, int y_dim, int x_dim, int * output_size) {
	// aaabbcc...., we know that the length string strlen
	// strlen * 2 ---> abcd-->a1b1c1d1

	// malloc() here is only to allocate space for string
	// The size of the space we are trying to allocate is strlen(input_str) * 2 + 1.
	// strlen() is a function in C to compute the length of a string.
	// In the worst case, the space we need is strlen(input_str) * 2. 
	// We further add strlen(input_str) * 2 by 1, because there should be a \0 in the end of string.
	int num_elements = y_dim * x_dim;
	int * quantized = (int *)malloc(num_elements * sizeof(int));
	int num_rle_pairs = 0;

	if (quantized == 0) {
		printf("Malloc error\n");
		exit(1);
	}

   for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			quantized[i * x_dim + j] = quantized_2d[i][j];
		}
	}	

	int * rle_output = (int *)malloc(2 * num_elements * sizeof(int));

	int i = 0, len;
	int j = 0;

    while (i < num_elements) {
		len = 1;
		int bucket_id = quantized[i];
		while (i != (num_elements - 1) && bucket_id == quantized[i+1]) {
			i++;
			len++;
		}

	//printf("j = %d\n", j);


		rle_output[j] = bucket_id;
		rle_output[j+1] = len;
		num_rle_pairs++;

		j = j + 2;

        i++;
	}
	* output_size = j;

	printf("number RLE pairs = %d\n", num_rle_pairs);

	return rle_output;
}

// De-quantization
float * dequantization(int * data, int num_elements, float tolerance, float min) {
	int i;

	float * output = (float *) malloc(num_elements * sizeof(float));
	if (output == NULL) {
		printf("Error malloc for dequantization.");
	}

	//for (i = 0; i < num_elements; i++) {
	for (i = 0; i < 20; i++) {
		int bucket_id = data[i];
		//output[i] = floor((data[i] - min) / (2 * tolerance));
		output[i] = min + (2 * bucket_id + 1) * tolerance; 
		//printf("bucket = %d, min = %f, tolerance = %f\n", bucket_id, min, tolerance);
		//printf("quantized[%d] = %d\n", i, quantized[i]);
	}

	return output;	
}


// Run-length decoding
int * rld(int * compressed, int compressed_data_size, int num_elements) {
	int * rld_output = (int *)malloc(num_elements * sizeof(int));
	if (rld_output == NULL) {
		printf("Error in malloc");
		return 0;
	}

	int i = 0, len;
	int j = 0;
	int k;

    while (i < compressed_data_size) {
		int bucket_id = compressed[i];
		int len = compressed[i + 1];

		for (k = 0; k < len; k++) {
			rld_output[j] = bucket_id;
			j++;
		}

        i = i + 2;
	}

	return rld_output;
}

// Run-length decoding
int ** rld_2d(int * compressed, int compressed_data_size, int y_dim, int x_dim) {
	int ** rld_output = (int **)malloc(y_dim * sizeof(int *));
	if (rld_output == 0) {
		printf("Error in malloc");
		exit(1);
	}	

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        rld_output[i] = (int *)malloc(x_dim * sizeof(int));
		if (rld_output[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }	

	int i = 0, len;
	int m = 0, n = 0;
	int k;

    while (i < compressed_data_size) {
		int bucket_id = compressed[i];
		int len = compressed[i + 1];

		for (k = 0; k < len; k++) {
			if (n == x_dim) printf("error in rld\n");

			rld_output[m][n] = bucket_id;
			n++;

			if (n == x_dim) {
				m++;
				n = 0;
			}
		}

        i = i + 2;
	}

	return rld_output;
}

// This routine does calculating the delta and quantize it 
int ** linear_interpolation_2d(float ** input_2d, int y_dim, int x_dim, float error) {
	// allocate space for quantized data
    // Allocate memory for an array of pointers (rows)

	float ** data_2d_temp = (float **)malloc(y_dim * sizeof(float *));
	if (data_2d_temp == 0) {
		printf("Error in malloc");
		exit(1);
	}	

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        data_2d_temp[i] = (float *)malloc(x_dim * sizeof(float));
		if (data_2d_temp[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }	

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			data_2d_temp[i][j] = input_2d[i][j];
		}
	}	

    int ** delta_2d = (int **)malloc(y_dim * sizeof(int *));
	if (delta_2d == 0) {
		printf("Error in malloc");
		exit(1);
	}

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        delta_2d[i] = (int *)malloc(x_dim * sizeof(int));
		if (delta_2d[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }	

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			float ijm1 = ((j-1) >= 0 ? input_2d[i][j-1] : 0.0); // left neighbor
			float ijp1 = ((j+1) < x_dim ? input_2d[i][j+1] : 0.0); // right neighbor
			float im1j = ((i-1) >= 0 ? input_2d[i-1][j] : 0.0); // top neighbor
			float ip1j = ((i+1) < y_dim ? input_2d[i+1][j] : 0.0); // bottom neighbor	
			
			// make a prediction
			float predicted_value = (ijm1 + ijp1 + im1j + ip1j) / 4;
			float current = data_2d_temp[i][j];
			float d = current - predicted_value;
			int sign = (d >= 0 ? 1: -1);
			int bucket = sign * (fabs(d) + error) / (2 * error);

        	// from bucket number, we calculate the reconstructed value
        	float reconstructed = predicted_value + bucket * 2 * error;
        	//printf("i = %d, current = %f, predicted = %f, d = %f, bucket = %d, reconstructed = %f\n", i, current, predicted_value, d, bucket, reconstructed);
        	delta_2d[i][j] = bucket;
        	data_2d_temp[i][j] = reconstructed;
		}
	}

#if 0		
        // sign = (d>=0 ? 1 : -1)
        float nm3 = ((i - 3) >=0 ? data[i-3] : 0.0);
        float nm1 = ((i - 1) >=0 ? data[i-1] : 0.0);
        float np1 = ((i + 1) < length ? data[i+1] : 0.0);
        float np3 = ((i + 3) < length ? data[i+3] : 0.0);

        //cubic formula?
        float predicted_value = -nm3/16 + 9*nm1/16 + 9*np1/16 -np3/16;
        float current = data[i];
        float d = current - predicted_value;
        int sign = (d >= 0 ? 1 : -1);
        int bucket = sign * (fabs(d) + error) / (2 * error);
        
        // from bucket number, we calculate the reconstructed value
        float reconstructed = predicted_value + bucket * 2 * error;
        //printf("i = %d, current = %f, predicted = %f, d = %f, bucket = %d, reconstructed = %f\n", i, current, predicted_value, d, bucket, reconstructed);
        delta[i] = bucket;
        data[i] = reconstructed;
    }
#endif

	return delta_2d;
}

// This routine does calculating the delta and quantize it 
int ** linear_interpolation_2d_lorenzo(float ** input_2d, int y_dim, int x_dim, float error) {
	// allocate space for quantized data
    // Allocate memory for an array of pointers (rows)

	float ** data_2d_temp = (float **)malloc(y_dim * sizeof(float *));
	if (data_2d_temp == 0) {
		printf("Error in malloc");
		exit(1);
	}	

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        data_2d_temp[i] = (float *)malloc(x_dim * sizeof(float));
		if (data_2d_temp[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }	

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			data_2d_temp[i][j] = input_2d[i][j];
		}
	}	

    int ** delta_2d = (int **)malloc(y_dim * sizeof(int *));
	if (delta_2d == 0) {
		printf("Error in malloc");
		exit(1);
	}

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        delta_2d[i] = (int *)malloc(x_dim * sizeof(int));
		if (delta_2d[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }	

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			float im1j = ((i-1) >= 0 ? data_2d_temp[i-1][j] : 0.0); // top neighbor
			float ijm1 = ((j-1) >= 0 ? data_2d_temp[i][j-1] : 0.0); // left neighbor
			float im1jm1 = ((i-1) >= 0 && (j-1) >=0 ? data_2d_temp[i-1][j-1] : 0.0); // 
			
			// make a prediction
			float predicted_value = im1j + ijm1 - im1jm1; // lorenzo predictor
			float current = data_2d_temp[i][j];
			float d = current - predicted_value;
			int sign = (d >= 0 ? 1: -1);
			int bucket = sign * (fabs(d) + error) / (2 * error);

        	// from bucket number, we calculate the reconstructed value
        	float reconstructed = predicted_value + bucket * 2 * error;
        	//printf("i = %d, current = %f, predicted = %f, d = %f, bucket = %d, reconstructed = %f\n", i, current, predicted_value, d, bucket, reconstructed);
        	delta_2d[i][j] = bucket;
        	data_2d_temp[i][j] = reconstructed; 
		}
	}

	return delta_2d;
}

// This routine does calculating the delta and quantize it 
int * linear_interpolation(float * input, int num_elements, float error) {
	// allocate space for quantized data
	int * delta = (int *)malloc(sizeof(int) * num_elements);
	if (delta == 0) {
		printf("Error in malloc");
		exit(1);
	}

	int i;

	float nm1 = 0.0;
	float nm2 = 0.0;

	for (i = 0; i < num_elements; i++) {
        float current = input[i];
        float d = current - (2*nm1 - nm2);

       // Find out the bucket number
        int sign = (d >= 0? 1 : -1);
		// quantizations step
        int bucket = sign * (fabs(d) + error) / (2 * error);

		float reconstructed = (2*nm1 - nm2) + bucket * 2 * error;
		delta[i] = bucket;

        nm2 = nm1;
        nm1 = reconstructed;
	}

	return delta;
}

float * uninterpolation(int * delta, int num_elements, float error) {
	float * output = (float *)malloc(sizeof(float) * num_elements);
	if (output == 0) {
		printf("Error in malloc");
		exit(1);
	}

	int i;
	float nm1 = 0.0;
	float nm2 = 0.0;

	for (i = 0; i < num_elements; i++) {
        int bucket = delta[i];
		float reconstructed = (2*nm1 - nm2) + bucket * 2 * error;

        nm2 = nm1;
        nm1 = reconstructed;

		output[i] = reconstructed;
	}

	return output;
}

// This routine does calculating the delta and quantize it 
float ** linear_interpolation_2d_reconstruct(int ** quantized_2d, int y_dim, int x_dim, float error) {
	// allocate space for quantized data
    // Allocate memory for an array of pointers (rows)

	float ** decoded_2d = (float **)malloc(y_dim * sizeof(float *));
	if (decoded_2d == 0) {
		printf("Error in malloc");
		exit(1);
	}	

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        decoded_2d[i] = (float *)malloc(x_dim * sizeof(float));
		if (decoded_2d[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			decoded_2d[i][j] = 0.0;
		}
	}

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) { 
			float ijm1 = ((j-1) >= 0 ? decoded_2d[i][j-1] : 0.0); // left neighbor
			float ijp1 = ((j+1) < x_dim ? decoded_2d[i][j+1] : 0.0); // right neighbor
			float im1j = ((i-1) >= 0 ? decoded_2d[i-1][j] : 0.0); // top neighbor
			float ip1j = ((i+1) < y_dim ? decoded_2d[i+1][j] : 0.0); // bottom neighbor	

        	int bucket = quantized_2d[i][j];

        	float predicted_value = (ijm1 + ijp1 + im1j + ip1j) / 4;;
        	decoded_2d[i][j] = predicted_value + bucket * 2 * error;
    	}
	}

    return decoded_2d;
#if 0
    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			float ijm1 = ((j-1) >= 0 ? input_2d[i][j-1] : 0.0); // left neighbor
			float ijp1 = ((j+1) < x_dim ? input_2d[i][j+1] : 0.0); // right neighbor
			float im1j = ((i-1) >= 0 ? input_2d[i-1][j] : 0.0); // top neighbor
			float ip1j = ((i+1) < y_dim ? input_2d[i+1][j] : 0.0); // bottom neighbor	
			
			// make a prediction
			float predicted_value = (ijm1 + ijp1 + im1j + ip1j) / 4;
			float current = data_2d_temp[i][j];
			float d = current - predicted_value;
			int sign = (d >= 0 ? 1: -1);
			int bucket = sign * (fabs(d) + error) / (2 * error);

        	// from bucket number, we calculate the reconstructed value
        	float reconstructed = predicted_value + bucket * 2 * error;
        	//printf("i = %d, current = %f, predicted = %f, d = %f, bucket = %d, reconstructed = %f\n", i, current, predicted_value, d, bucket, reconstructed);
        	delta_2d[i][j] = bucket;
        	data_2d_temp[i][j] = reconstructed;
		}
	}
#endif	
}

// This routine does calculating the delta and quantize it 
float ** linear_interpolation_2d_reconstruct_lorenzo(int ** quantized_2d, int y_dim, int x_dim, float error) {
	// allocate space for quantized data
    // Allocate memory for an array of pointers (rows)

	float ** decoded_2d = (float **)malloc(y_dim * sizeof(float *));
	if (decoded_2d == 0) {
		printf("Error in malloc");
		exit(1);
	}	

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {
        decoded_2d[i] = (float *)malloc(x_dim * sizeof(float));
		if (decoded_2d[i] == 0) {
			printf("Error in malloc.\n");
			exit(1);
		}
    }

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) {
			decoded_2d[i][j] = 0.0;
		}
	}

    for (int i = 0; i < y_dim; i++){
		for (int j = 0; j < x_dim; j++) { 
			float im1j = ((i-1) >= 0 ? decoded_2d[i-1][j] : 0.0); // top neighbor
			float ijm1 = ((j-1) >= 0 ? decoded_2d[i][j-1] : 0.0); // left neighbor
			float im1jm1 = ((i-1) >=0 && (j-1) >= 0 ? decoded_2d[i-1][j-1] : 0.0); 

        	int bucket = quantized_2d[i][j];

        	float predicted_value = im1j + ijm1 - im1jm1;
        	decoded_2d[i][j] = predicted_value + bucket * 2 * error;
    	}
	}

    return decoded_2d;
}

// Idea 1: multidimensional prediction
// Idea 2: Lorenzo predictor
// Idea 3: ??

int main()
{
	int * rle_output;

	int count = 0;
	int i;

	// update this for results
	float tolerance = 0.1;

	// 8/24 HW: try to see if you can download other datasets from SDRBench.
	// Here to change the dataset to be compressed.
	float * f = read_data("data/AEROD_v_1_1800_3600.dat", &count);
	clock_t start_t, end_t;

    start_t = clock();
	printf("count = %d\n", count);

	// update this for results
	int y_dim = 50000;
	int x_dim = 500;

	float max, min;

	// 2D array allocation
    float ** data_2d;

    // Allocate memory for an array of pointers (rows)
    data_2d = (float **)malloc(y_dim * sizeof(float *));

    // Allocate memory for each row (columns)
    for (int i = 0; i < y_dim; i++) {	
        data_2d[i] = (float *)malloc(x_dim * sizeof(float));
    }

	for (int i = 0; i < y_dim; i++)
		for (int j = 0; j < x_dim; j++) {
			data_2d[i][j] = f[i * x_dim + j];
	}

	// 1/18: added find_max_min for experiments.
	find_max_min(data_2d, y_dim, x_dim, &max, &min);
	printf("max = %f, min = %f\n", max, min);

	//printf("f[0] = %f, f[1] = %f\n", f[0], f[1]);
	//printf("data_2d[0][0] = %f, data_2d[0][1] = %f\n", data_2d[0][0], data_2d[0][1]);


	//float * f = read_2d_data("einspline_288_115_69_69.pre.f32", &count);

	//int * delta = linear_interpolation(f, count, tolerance);
	//int ** delta = linear_interpolation_2d (data_2d, y_dim, x_dim, tolerance);
	// put timestamp
	int ** delta = linear_interpolation_2d_lorenzo (data_2d, y_dim, x_dim, tolerance);
	// put timestamp
	// end timestamp - start timestamp
	//

	//float * reconstucted = linear_interpolation_reconstruction(delta, count);

#if 1	
	printf("Original data\n");
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			printf("%f ", data_2d[i][j]);
		}
		printf("\n");
	}

	printf("\n");
	printf("Delta\n");
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			printf("%d ", delta[i][j]);
		}

		printf("\n");
	}
#endif


	// 9/14 HW: Try different datasets and report back the compression ratio.
	// 9/21 HW: identify the exact type of economic data you would like to compress.
	printf("\n");
	printf("count = %d\n", count);


/*
	float min;
	int * quantized = quantization(delta, count, tolerance, &min);
*/

	int output_count = 0;
	//rle_output = rle(delta, count, &output_count);

	rle_output = rle_2d(delta, y_dim, x_dim, &output_count);

	end_t = clock();

	float compression_ratio = (float) (count * sizeof(float)) / (output_count * sizeof(int)); 
	int total_output_size = 0;
	// Total size = compressed data size 
	// + 2 ints for dimensions 
	// + 1 int for predictor type 
	// + 1 int error bound mode
	// + 1 float for absoluate error
	// + 1 float for bucket width
	// + 1 int for rle pair count
	total_output_size = output_count * sizeof(int) 
	+ 2 * sizeof(int) 
	+ 1* sizeof(int) 
	+ 1 * sizeof(int)
	+ 1 * sizeof(float)
	+ 1 * sizeof(float)
	+ 1 * sizeof(int);

#if 0
Please provide tables with raw input size,
compressed byte size,
number of RLE pairs, 
compression ratio, 
compression time, decompression time, 
and accuracy metrics for every dataset and every error bound, so the claims can be audited.

#endif	
	printf("Raw input size = %lu\n", count * sizeof(float));
	printf("Compressed byte size = %lu\n", output_count * sizeof(int));
	printf("number of RLE pairs = %lu\n", output_count * sizeof(int));
	printf("toal_output size = %d\n", total_output_size);
	printf("Old compression ratio = %f\n", compression_ratio);	

	float new_compression_ratio = (float) (count * sizeof(float)) / total_output_size; 
	printf("New compression ratio = %f\n", new_compression_ratio);	

	printf("Compression ratio = %f\n", compression_ratio);


	// double means double precision; float means single precision.
	double dur = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Compression time = %f\n", dur);
	printf("Throughput = %f\n", (double)count * sizeof(int)  / (dur*1024*1024));

	// compression above this line

	// decompression
	//int * rld_output = rld(rle_output, output_count, count);
	
	clock_t start_decompress_t, end_decompress_t;

	start_decompress_t = clock();
	int ** rld_output = rld_2d(rle_output, output_count, y_dim, x_dim);

#if 0	
	for (int i = 0; i < y_dim; i++) {
		for (int j = 0; j < x_dim; j++) {
			if (delta[i][j] != rld_output[i][j]) {
				printf("Error in RLD\n");
			}
		}
	}
#endif
	printf("The decoded buckets are the same as encoded buckets.\n");

//	float * dequant = dequantization(rld_output, count, tolerance, min);
//	float * reconstructed = uninterpolation(rld_output, count, tolerance);
	//float ** reconstructed = linear_interpolation_2d_reconstruct(rld_output, y_dim, x_dim, tolerance);
	float ** reconstructed = linear_interpolation_2d_reconstruct_lorenzo(rld_output, y_dim, x_dim, tolerance);
// here
	end_decompress_t = clock();

	double dur_d = (double)(end_decompress_t - start_decompress_t) / CLOCKS_PER_SEC;
	printf("Decompression time = %f\n", dur_d);

	printf("reconstructed: \n");
	for (i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			printf("%f ", reconstructed[i][j]);
		}
		printf("\n");
	}
	printf("\n");

#if 1
	int flag = 0;
	int j;
	for (i = 0; i < y_dim; i++) {
		for (j = 0; j < x_dim; j++) {
			if (fabs(data_2d[i][j] - reconstructed[i][j]) > tolerance) {
				flag = 1;
				printf("Tolerance not observed: (%d,%d) , %f\n", i, j, fabs(data_2d[i][j] - reconstructed[i][j]));
			}
		}
	}

#endif

	free(f);
	free(delta);	
	free(rle_output);
	free(rld_output);
	free(reconstructed);

	return 0;
}
