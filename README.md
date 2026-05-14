For my honors contract my Senior semester, I chose to work with my IT383 – Principles of Operating Systems professor to deepen my knowledge of the Linux Kernel by developing a Linux module, also known as a driver. When we originally discussed my honors contract, I wanted to develop a very simple keyboard driver. Although the semester got away from me, I was able to successfully develop a simple button press module. 

Before we discuss what it does, I should first show my references:

1.	“Linux Device Driver Development: Second Edition” by John Madieu
When I first discussed with Dr. Suh regarding creating a keyboard driver, he recommended I use “Linux Device Drivers, 3rd Edition” by Jonathan Corbet, Alessandro Rubini and Greg Kroah-Hartman. However, as I began reading this book it became abundantly clear that it was too outdated to be useful for my project (released in 2005). Linux Device Driver Development: Second Edition is a much more updated book, being released in 2022. I began reading this book at the beginning of the semester, and it helped me gain a better understanding of the Linux kernel (which was very beneficial for my first midterm exam). It provided many examples such as a skeleton for Linux modules, which helped walk me through important structures. Some of those were the device struct, device_driver struct, and bus_type.

2.	The Linux Kernel Archives (https://www.kernel.org/)
This was used as a wiki for any issues I came across. Specifically, I had major issues when my book would say “build a linux tree”, as it would not explain any deeper than that. This helped me get pointed in the right direction about how to do exactly that, ultimately creating a custom 5.10.0 linux kernel (which is what the book uses for its examples).

3.	LLM such as Gemini

Gemini was used as a resource to help point me in the direction of what chapters in my selected book would be most beneficial in this project, as I knew I wouldn’t have time to read all 17 chapters.

Module Structure and walkthrough

First thing we need to do is create the actual module file. It begins as a .c file, with the following functions (we’ll use this helloworld.c file as an example):
1.	We need to include the <linux/module.h> and <linux/init.h> header files to allow our initialization and exit functions to run.
2.	Static int __init helloworld_init(): On module loading, it will call the module_init using our helloworld_init function. This is where we will initialize all our important pieces that allow our module to run
3.	Static int __exit helloworld_exit(): On module_exit() call, we will run the helloworld_exit function, which handles releasing any important pieces of data, such as interrupt request lines and unloading the modules from handlers. 
 

<img width="700" height="469" alt="image" src="https://github.com/user-attachments/assets/b296892a-ac5a-4c6a-b06e-c27e8d03bb04" />




Let’s move our focus to the mybutton.c file.
 
We will want to include a few header files, importantly:
	Linux/kernel.h
	Linux/interrupt.h
	Asm/irq.h
	Asm/io.h

As well as defining:
	BUTTON_IRQ:
	BUTTON_PORT: 

__init button_init(void):

<img width="873" height="497" alt="image" src="https://github.com/user-attachments/assets/afea5f96-584e-4fc3-97d7-378c3f1395eb" />

 
We check if there are any errors prior to registering the device. If no errors occurred, set the button_dev BIT_MASK and key_bit (we tell the system this device inputs key events and which buttons it has)

We then register the device using input_register_device(button_dev), and if it returns 0, we return.

__exit button_exit(void):

<img width="975" height="302" alt="image" src="https://github.com/user-attachments/assets/db948c87-7654-4043-b7c4-e872f02c08b7" />

 
This function is used to ensure that when we unload the module that all appropriate resources are released.

Irqreturn_t button_interrupt():

<img width="975" height="326" alt="image" src="https://github.com/user-attachments/assets/a17ea427-4d54-4246-ac4c-d06a2e509381" />

 
This is the function that handles the button press interrupt. It uses the kernel’s input_report_key, using the button_dev (which is the input_dev struct), our defined BTN_0, and our value (1, indicating the button has been pressed) using a low-level I/O function.

Once the input has been reported, we must sync our button press to let the CPU know that we have completed our message.

 
Initializing the module:
 

<img width="975" height="271" alt="image" src="https://github.com/user-attachments/assets/2d7bc59b-2be5-43bc-bf04-c1b1129170be" />




Showing the device itself has been registered (though at the moment of this paper I was unable to get the device name to link up properly).

 <img width="698" height="266" alt="image" src="https://github.com/user-attachments/assets/f7b4b81f-5628-4c0f-b4d6-bbd6652dd317" />


Using evmu-event to simulate the button press (since I was running this module on a linux virtual machine)

<img width="975" height="184" alt="image" src="https://github.com/user-attachments/assets/7b4d5fa8-575a-4f40-8042-0e7916c57cc1" />


Using evtest to display the events (ie, button being pressed)
 
<img width="975" height="394" alt="image" src="https://github.com/user-attachments/assets/369f415d-6918-473d-8305-67a5951cb093" />
