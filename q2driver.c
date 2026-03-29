#include <linux/init.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/slab.h>

MODULE_AUTHOR("Tyler Bowman");
MODULE_DESCRIPTION("q2driver");
MODULE_LICENSE("GPL");

#define MAX_ARRAY_SIZE 1000 

static char write_data[MAX_ARRAY_SIZE];

static int data_end = 0;

static struct proc_dir_entry* proc_entry;

static ssize_t custom_read(struct file* file, char __user* user_buffer, size_t count, loff_t* offset)
{
	int size = data_end - *offset;
	int data_read_count = 0;
	if(size <= 0){
		data_end = 0;
		return 0;
	}
	if(count > size){
		data_read_count = size;
	} else{
		data_read_count = count;
	}
	
	if(copy_to_user(user_buffer, write_data + *offset, data_read_count)){
		return -EFAULT;
	}
	*offset += data_read_count;

	return data_read_count;
}

static ssize_t custom_write(struct file* file, const char __user* user_buffer, size_t count, loff_t* offset)
{
	if(data_end + count > MAX_ARRAY_SIZE){
		return -ENOMEM;
	}
	
	if(copy_from_user(write_data + data_end, user_buffer, count))
        	return -EFAULT;
	
	data_end += count;
    	return count;
}

static struct proc_ops fops = {
	.proc_read = custom_read,
	.proc_write = custom_write
};

static int __init custom_init(void) {
	proc_entry = proc_create("q2driver", 0666, NULL, &fops);
	return 0;
}

static void __exit custom_exit(void) {
	proc_remove(proc_entry);
}

module_init(custom_init);
module_exit(custom_exit);