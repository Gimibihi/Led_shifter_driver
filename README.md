Should be added to device tree of the linux kernel

&spi {
	status = "okay";
	pinctrl-names = "default";
	pinctrl-0 = <&spi0_gpio7>;
	ledshifter@0 {
		compatible = "etx,led-shifter";
		reg = <0>;
		spi-max-frequency = <5000000>;
		latch-gpios = <&gpio 25 GPIO_ACTIVE_HIGH>;
	};
};