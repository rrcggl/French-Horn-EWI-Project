import math

def quantize(data_point, bit, amplitude, input = []):
    temp_data = data_point
    output = input
    if temp_data >= 0:
        temp_data *= 2
        temp_data -= amplitude
        output.append(1)
        if bit == 0:
            return output
        else:
            return quantize(temp_data, bit-1, amplitude, output)
    if temp_data < 0:
        temp_data *= 2
        temp_data += amplitude
        output.append(0)
        if bit == 0:
            return output
        else:
            return quantize(temp_data, bit-1, amplitude, output)

bits = [[],[],[]]
samples = 44000

for x in range(samples):
    float_sample = quantize(math.sin(439*2*math.pi*x/samples),2,1,[])
    for i in [0,1,2]: 
        bits[i].append(float_sample[i])

with open("pythonoutput.txt", "w") as file:
    for i in [0, 1, 2]:
        temp_bits = f"{{{bits[i]}}}"
        temp_str = f"bool sin_sample{i+1}[44000] = {temp_bits.replace('[','').replace(']','')};\n"
        file.write(temp_str)