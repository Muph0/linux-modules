TREE_FILE := my_overlay

$(TREE_FILE).dtbo: $(TREE_FILE).dts
	dtc -I dts -O dtb $< -o $@

clean:
	rm -f *.dtbo
