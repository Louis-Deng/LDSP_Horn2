function plotBore(s, Zin, h, label)
figure;
subplot(2,1,1);
plot((0:s.N-1)*1000/s.fs, h/s.Zc(1));
grid on; xlim([0 20]); xlabel('Time (ms)'); ylabel('Pressure / Zc1');
title([label ' - unit flow impulse']);
subplot(2,1,2);
plot(s.f, abs(Zin/s.Zc(1)));
grid on; xlim([0 10000]); xlabel('Frequency (Hz)'); ylabel('|Zin| / Zc1');
end
