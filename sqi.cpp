#include <opencv2/opencv.hpp>

using namespace std;

cv::Mat heflin_sqi_norm(cv::Mat input_img, float filter_size, float filter_sd) {

	cv::Mat smoothed_img;
	cv::Mat q_img;
	cv::Mat SQI_img;
	cv::Mat output_img;
	int i, j;
	uchar temp, temp_s;

	float temp_x, temp_y, temp_z, temp_val;
	float max, min, factor, mean;
	float my_float;

	output_img.create(input_img.rows, input_img.cols, CV_8UC1);
	smoothed_img.create(input_img.rows, input_img.cols, CV_8UC(1));

	q_img.create(input_img.rows, input_img.cols, CV_32FC(1));

	SQI_img.create(input_img.rows, input_img.cols, CV_8UC1);
	cv::GaussianBlur(input_img, smoothed_img, cv::Size(filter_size, filter_sd), 0, 0);


	max = 0;
	min = 1000;

	uchar* inputPixelPtr;
	uchar* smoothedImgPtr;
	float* qImgPtr;
	//form quotient image
	for (i = 0; i < input_img.rows; i++)
	{
		inputPixelPtr = input_img.ptr<uchar>(i);
		smoothedImgPtr = smoothed_img.ptr<uchar>(i);
		qImgPtr = q_img.ptr<float>(i);
		for (j = 0; j < input_img.cols; j++) {
			//get pixel from input image
			//temp = input_img.at<uchar>(i,j);
			temp = *inputPixelPtr;

			//std::cout << "temp: " << (int)temp << std::endl;
			//divide by 255 to make values range from 0.0-1.0
			my_float = (float)temp;
			temp_x = my_float / (float)255;

			//get pixel from smoothed image
			temp_s = *smoothedImgPtr;

			my_float = (float)temp_s;
			//divide by 255 to make values range from 0.0-1.0
			temp_y = my_float / (float)255;

			if (temp_y == 0)
				*qImgPtr = 0;
			else
				*qImgPtr = temp_x / temp_y;

			//divide the two pixel values
			temp_z = *qImgPtr;

			*qImgPtr = temp_z;
			//find max and min of q_img
			if (temp_z > max)
				max = temp_z;
			if (temp_z < min)
				min = temp_z;
			inputPixelPtr++;
			smoothedImgPtr++;
			qImgPtr++;
		}
	}

	//cv::namedWindow("SMOOTH", 0);
	//cv::imshow("SMOOTH",smoothed_img);
	//cv::imshow("SMOOTH1",smoothed_img1);
	//cv::namedWindow("INITIAL QUOTIENT", 0);
	float* q_imgPtr;
	/*
	  factor = (max - min);

	  //normalize q_image
	  for (i = 0; i < q_img.rows; i++)
		{
		  q_imgPtr = q_img.ptr<float>(i);
		  for (j = 0; j < q_img.cols; j++) {
		//temp_x = q_img.at<float>(i,j);
		temp_x = *q_imgPtr;
		temp_x = temp_x - min;
		temp_z = temp_x / factor;
		q_imgPtr++;
		//fprintf(stderr,"temp_data: %f  temp-min: %f  temp/factor: %f\r\n",temp_x,temp_y,temp_z);
		  }
		}
	*/


	//find mean of the image
	temp_x = 0;
	for (i = 0; i < q_img.rows; i++)
	{
		q_imgPtr = q_img.ptr<float>(i);
		for (j = 0; j < q_img.cols; j++) {
			//temp_val = q_img.at<float>(i,j);
			temp_val = *q_imgPtr;
			temp_x += temp_val;
			q_imgPtr++;
			// temp_x +=((float *)(q_img->imageData + i*q_img->widthStep))[j];
		}
	}

	mean = temp_x / (q_img.rows * q_img.cols);

	//final normalize q_image
	for (i = 0; i < q_img.rows; i++)
	{
		q_imgPtr = q_img.ptr<float>(i);
		for (j = 0; j < q_img.cols; j++) {
			//temp_x = q_img.at<float>(i,j);
			temp_x = *q_imgPtr;
			temp_x = (-1) * temp_x / mean;
			temp_x = 1 - exp((double)temp_x);
			//q_img.at<float>(i,j) = temp_x;
			*q_imgPtr = temp_x;
			q_imgPtr++;
		}
	}

	//convert back to uint8
	uchar* output_imgPtr;
	for (i = 0; i < q_img.rows; i++)

	{
		q_imgPtr = q_img.ptr<float>(i);
		output_imgPtr = output_img.ptr<uchar>(i);

		for (j = 0; j < q_img.cols; j++) {
			//get pixel from quotient image
			//temp_x = q_img.at<float>(i,j);
			temp_x = *q_imgPtr;
			//divide by 255 to make values range from 0.0-1.0
			temp = (uchar)(temp_x * 255);
			*output_imgPtr = temp;
			//output_img.at<uchar>(i,j) = temp;
			q_imgPtr++;
			output_imgPtr++;
			//std::cout << "temp: " << (int)input_img.at<uchar>(i,j) << std::endl;
		}
	}

	return output_img;
	/*
	  cv::namedWindow("INPUT", 0);
	  cv::imshow("INPUT",input_img);

	  cv::namedWindow("SMOOTH", 0);
	  cv::imshow("SMOOTH",smoothed_img);

	  cv::namedWindow("QUOTIENT", 0);
	  cv::imshow("QUOTIENT",q_img);

	  cv::namedWindow("OUTPUT", 0);
	  cv::imshow("OUTPUT",output_img);

	  cv::waitKey(0);
	  //cvReleaseImage(&smoothed_img);
	  //cvReleaseImage(&q_img);
	  //cvReleaseImage(&SQI_img);
	  */
	  //std::ostringstream foo;
	  //foo << "/media/ceiuser/251240977852BEA1/BNSF_Data_12-4/Dec-04-2020_26/resize_crop/IR_SQI/" << loopVal << ".png";
	  //cv::imwrite(foo.str(), output_img);
}
