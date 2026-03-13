#include <linux/module.h>
#include <linux/pci.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>

#define DRIVER_NAME "pcie"
#define VENDOR_ID 0x8086
#define DEVICE_ID 0x10fb

/* BAR0 mapped address */
static void __iomem *bar0_addr;

static const struct pci_device_id pcie_ids[] = {
    { PCI_DEVICE(VENDOR_ID, DEVICE_ID) },
    { 0, }
};

MODULE_DEVICE_TABLE(pci, pcie_ids);

static irqreturn_t irq_handler(int irq, void *dev_id)
{
    printk(KERN_INFO "PCIe interrupt received\n");
    return IRQ_HANDLED;
}

static int pcie_probe(struct pci_dev *pdev,
                            const struct pci_device_id *id)
{
    int ret;

    printk(KERN_INFO "PCIe device detected\n");

    ret = pci_enable_device(pdev);
    if (ret)
        return ret;

    ret = pci_request_regions(pdev, DRIVER_NAME);
    if (ret) {
        pci_disable_device(pdev);
        return ret;
    }

    pci_set_master(pdev);
    bar0_addr = pci_iomap(pdev, 0, 0);
    if (!bar0_addr) {
        pci_release_regions(pdev);
        pci_disable_device(pdev);
        return -ENOMEM;
    }

    printk(KERN_INFO "BAR0 mapped successfully\n");

    ret = request_irq(pdev->irq, irq_handler,
                      IRQF_SHARED, DRIVER_NAME, pdev);
    if (ret) {
        pci_iounmap(pdev, bar0_addr);
        pci_release_regions(pdev);
        pci_disable_device(pdev);
        return ret;
    }

    printk(KERN_INFO "PCIe driver initialized successfully\n");

    return 0;
}

static void pcie_remove(struct pci_dev *pdev)
{
    printk(KERN_INFO "Removing PCIe device\n");

    free_irq(pdev->irq, pdev);
    pci_iounmap(pdev, bar0_addr);
    pci_release_regions(pdev);
    pci_disable_device(pdev);
}

static struct pci_driver pcie_driver = {
    .name = DRIVER_NAME,
    .id_table = pcie_ids,
    .probe = pcie_probe,
    .remove = pcie_remove,
};

static int __init pcie_init(void)
{
    printk(KERN_INFO "Loading PCIe sample driver\n");
    dump_stack();
    return pci_register_driver(&pcie_driver);
}

static void __exit pcie_exit(void)
{
    pci_unregister_driver(&pcie_driver);
    printk(KERN_INFO "Unloading PCIe sample driver\n");
}

module_init(pcie_init);
module_exit(pcie_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Akhila");
MODULE_DESCRIPTION("Sample PCIe Driver with device ID");