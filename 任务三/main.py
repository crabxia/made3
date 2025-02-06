import sensor, image, time
from machine import UART
import json,pyb

sensor.reset()
sensor.set_pixformat(sensor.RGB565)


sensor.set_framesize(sensor.QVGA)
sensor.skip_frames(time = 2000)
uart = UART(1, 9600)

ROI_ALL=(0,0,320,240)
ROI_LT=(30,30,15,15)
ROI_LB=(30,200,15,15)
ROI_RT=(270,30,15,15)
ROI_RB=(270,200,15,15)

#block_box_color = (28, 55, 0, 16, -1, 28) #识别特定颜色的物体
block_box_color = (30, 100, 15, 127, 15, 127)
# block_box_color = (40,60,-25,10,0,30)
yellow_threshold   = (65, 100, -10, 6, 24, 51)

count_l=0
count_r=0

def expand_roi(roi):
     #set for QQVGA 160*120
    extra = 5
    win_size = (640, 480)
    (x, y, width, height) = roi
    new_roi = [x-extra, y-extra, width+2*extra, height+2*extra]

    if new_roi[0] < 0:
        new_roi[0] = 0
    if new_roi[1] < 0:
        new_roi[1] = 0
    if new_roi[2] > win_size[0]:
        new_roi[2] = win_size[0]
    if new_roi[3] > win_size[1]:
        new_roi[3] = win_size[1]

    return tuple(new_roi)

i = 0
clock = time.clock()

while(True):
    clock.tick()
    img = sensor.snapshot()
    #图像变化
    # img.replace(img,vflip=True, hmirror=True, transpose=False)

    #x,y x,y rgb
    img.draw_line(0,200,320,200,(0,255,0),thinkness = 1)


    find_block = img.find_blobs([block_box_color], area_threshold=10000)
    if find_block:
    #如果找到了目标颜色
        for blob in find_block:
        #迭代找到的目标颜色区域
            is_line = False
            max_line = None
            max_length = -1
            is_block = 0

            new_roi = expand_roi(blob.rect())


            # Draw a rect around the blob.
            img.draw_rectangle(new_roi) # rect
            #img.draw_rectangle(blob.rect()) # rect
            #用矩形标记出目标颜色区域
            img.draw_cross(blob[5], blob[6]) # cx, cy

            ltx = new_roi[0] #Left Top X
            lty = new_roi[1] #Left Top Y

            lbx = new_roi[0] #Left Bottom X
            lby = new_roi[1] + new_roi[3] #Left Bottom Y

            rtx = new_roi[0] + new_roi[2]
            rty = new_roi[1]

            rbx = new_roi[0] + new_roi[2]
            rby = new_roi[1] + new_roi[3]

            print("ltx=",ltx,"lty=",lty)
            print("lbx=",lbx,"lby=",lby)
            print("rtx=",rtx,"rty=",rty)
            print("rbx=",rbx,"rby=",rby)
            print("\n")

            if lby > 200 and (320 - rtx) < ltx:
                count_l+=1
                if count_l>10:
                    count_l=0
                    print("turn_left")
                    try:
                        uart.write('l\n')
                    except Exception as e:
                        print("UART发送失败：", e)


            if lby > 200 and (320 - rtx) > ltx:
                count_r+=1
                if count_r>10:
                    count_r=0
                    print("turn_right")
                    try:
                        uart.write('r\n')
                    except Exception as e:
                        print("UART发送失败：", e)

                # 添加适当的延时，降低程序的运行频率
            # time.sleep(500) #降低程序的运行频率，减轻CPU的负担
            # pyb.delay(500)

