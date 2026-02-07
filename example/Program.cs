class Program
{
    static void Main(string[] args)
    {
        var exe = "./meeting_app";
        var p = new Process();
        p.StartInfo.FileName = exe;
        p.StartInfo.UseShellExecute = false;
        p.StartInfo.RedirectStandardOutput = true;
        p.StartInfo.RedirectStandardError = true;
        try
        {
            p.Start();
            string stdout = p.StandardOutput.ReadToEnd();
            string stderr = p.StandardError.ReadToEnd();
            p.WaitForExit();
            Console.WriteLine("--- STDOUT ---");
            Console.WriteLine(stdout);
            if (!string.IsNullOrEmpty(stderr))
            {
                Console.WriteLine("--- STDERR ---");
                Console.WriteLine(stderr);
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Failed to run '{exe}': {ex.Message}");
        }
    }
}