# CS-110: Fundamentals of Computer Programming

## Assignment 3: Image Processing Using 2D Arrays

**[CLO-2]** Solve given real-world problem by applying appropriate programming concepts and techniques  
**Date:** 15/12/2026  
**Class:** BESE-17 A  
**Submitted by:** Shaheer Ahmad Mirza (586378)  
**Submitted to:** Dr. Momina Moetesum  
**School of Electrical Engineering and Computer Science (SEECS)**  
**National University of Sciences & Technology (NUST)**

## Project Documentation

Image Processing Using 2D Arrays applies three 3×3 spatial filters to a randomly generated grayscale image. The program demonstrates image storage in a two-dimensional array, boundary padding, kernel reversal, convolution, and display of the filtered result.

## Project overview

The image is stored as a 35×70 integer matrix. Each pixel is generated in the range 0–255 and displayed as a grayscale console block. The menu lets the user generate and display the image, choose a filter, apply convolution, and view the result as pixels or a numeric matrix.

## Processing procedure

1. Generate a 35×70 grayscale image with random pixel values from 0 through 255.
2. Build a 37×72 intermediate matrix. Copy the image into its center, extend nearest edge values along the border, and set each corner to the average of its three adjacent values.
3. Select a 3×3 kernel. The program reverses it across both axes before applying it; each supplied kernel is symmetric, so reversal does not change its values.
4. At each output pixel, multiply the overlapping 3×3 neighborhood by the kernel and add the products. Divide by 9 for averaging; use the sum directly for sharpening and edge detection.
5. Clamp each result to 0–255, store it in the 35×70 output matrix, and display the filtered image.

## Filter kernels

These are the coefficients assigned in the C++ source. Averaging uses the neighborhood mean; sharpening increases the center contribution relative to its four direct neighbors; edge detection responds to local intensity differences.

### Averaging

```text
1 1 1
1 1 1
1 1 1
```

### Sharpening

```text
 0 -1  0
-1  5 -1
 0 -1  0
```

### Edge detection

```text
 0 -1  0
-1  4 -1
 0 -1  0
```

## IMAGE PROCESSING

### Original Image

![Original Image](Screenshots/Original%20Image.png)

Screenshots of the three filters applied to the generated grayscale image are shown below. Each is presented separately so the pixel pattern remains legible.

### Averaging Filter

Local averaging smooths neighboring pixel variations.

![Averaging Filter](Screenshots/Averaging%20Filter.png)

### Sharpening Filter

The center-weighted kernel increases local contrast around transitions.

![Sharpening Filter](Screenshots/Sharpening%20Filter.png)

### Edge Detection Filter

The center-minus-neighbors kernel emphasizes local intensity changes.

![Edge Detection Filter](Screenshots/Edge%20Detection%20Filter.png)

## Handwritten comparison: edge detection

The handwritten example applies the edge detection kernel to a 5×5 matrix containing values 1 through 25. It follows the same neighborhood multiply-and-sum procedure as the program, using a small matrix so the arithmetic can be checked by hand.

### Manual use case

For the center pixel at row 3, column 3 (value 13), the 3×3 neighborhood is:

```text
 7  8  9
12 13 14
17 18 19
```

With kernel `[0, −1, 0; −1, 4, −1; 0, −1, 0]`, the weighted sum is `(0×7) + (−1×8) + (0×9) + (−1×12) + (4×13) + (−1×14) + (0×17) + (−1×18) + (0×19) = 0`. After clamping to 0–255, the output center pixel is 0.

### Comparison with the program

Both procedures center a 3×3 kernel over a pixel, multiply corresponding entries, sum the products, and clamp the result. The program repeats this for all 2,450 pixels in the 35×70 image, using the padded intermediate matrix at boundaries. The handwritten example makes one neighborhood calculation visible and checkable.

**Source check:** the handwritten reverse-kernel sketch appears to show +1 at the middle-right position. The source kernel has −1 there. The edge kernel is symmetric, so its correct 180° reversal is unchanged; use −1 for that coefficient when following the calculation.

## Handwritten work: complete edge detection procedure

The following pages reproduce the supplied handwritten procedure for comparison with the program output.

### Handwritten procedure, page 1 of 6

![Handwritten procedure, page 1](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_1.jpg)

### Handwritten procedure, page 2 of 6

![Handwritten procedure, page 2](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_2.jpg)

### Handwritten procedure, page 3 of 6

![Handwritten procedure, page 3](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_3.jpg)

### Handwritten procedure, page 4 of 6

![Handwritten procedure, page 4](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_4.jpg)

### Handwritten procedure, page 5 of 6

![Handwritten procedure, page 5](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_5.jpg)

### Handwritten procedure, page 6 of 6

![Handwritten procedure, page 6](Handwritten%20Work/Adobe%20Scan%20Dec%2015,%202026_6.jpg)
