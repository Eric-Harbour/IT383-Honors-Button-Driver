#include <linux/input.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>

#include <asm/irq.h>
#include <asm/io.h>

#define BUTTON_IRQ 10
#define BUTTON_PORT 0x60

static struct input_dev *button_dev;

/*Function used to register the button*/
static irqreturn_t button_interrupt(int irq, void *dummy)
{
	/*Button checks it's state and reports*/
	/*see uapi/linux/input-event-codes.h for code values*/
	input_report_key(button_dev, BTN_0, inb(BUTTON_PORT) &1);
	
	/*Sync the button report; indicates a complete message*/
	/*Super important for things like mouse movement; x & y change in parallel*/
	input_sync(button_dev);

	pr_info("Button Press successful!\n");

	return IRQ_HANDLED;
}

/*Signals to the CPU that we have requested an interrupt (avoids having the CPU poll constantly)*/
static int __init button_init(void)
{
	int error;

	if (request_irq(BUTTON_IRQ, button_interrupt, 0, "button", NULL)) {
		printk(KERN_ERR "button.c: Can't allocate irq %d\n", BUTTON_IRQ);
		return -EBUSY;
	}
	
	button_dev=input_allocate_device();
	if (!button_dev) {
		printk(KERN_ERR "button.c: not enough memory\n");
		error = -ENOMEM;
		goto err_free_irq;
	}

	button_dev->evbit[0] = BIT_MASK(EV_KEY);
	button_dev->keybit[BIT_WORD(BTN_0)] = BIT_MASK(BTN_0);
	button_dev->name = "mybutton_driver";

	error = input_register_device(button_dev);
	if (error) {
		printk(KERN_ERR "button.c: Failed to register device \n");
		goto err_free_dev;
	}
	return 0;

err_free_dev:
	input_free_device(button_dev);
err_free_irq:
	free_irq(BUTTON_IRQ, button_interrupt);
	return error;
}

/*signals to the CPU that our button press is complete and to release.*/
static void __exit button_exit(void)

{
	if (button_dev) {

		input_unregister_device(button_dev);
	}

	gpio_free(button_gpio);
	free_irq(BUTTON_IRQ, NULL);
	printk(KERN_INFO "mybutton.c: exit complete\n");
}

module_init(button_init);
module_exit(button_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("ERIC HARBOUR");
MODULE_DESCRIPTION("LINUX KERNEL MODULE: BUTTON REGISTER");
